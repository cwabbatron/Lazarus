
component = {
    name = "MyLuaComponent",
    id = 0,
    on_update = function(self)
        print("MyLuaComponent update")
        

        
        --add an entity using the entitymanager  
        local entity = EntityManager.add_entity()
        
        --our table is saved so we can store values in it
        self.id = entity.get_id()
        
        entity.add_component_cpp("NameComponent")

        print("Checking component add on created entity.")
        if not entity.has_component_cpp("NameComponent") then
            print("Failed! we dont have NameComponent")
        else
            print("SUCCESS! we have NameComponent")
        end
    end,
    on_attach = function(self)
        print("attached")
    end,

    on_deattach = function(self)
        print("GONE")
    end,
}