      * ==================================================================
      * COPYBOOK : ROUF05HO - EMEA1FLEET ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUF05HO.
           05  ROUF-REC-TYPE        PIC X(2).
           05  ROUF-ROUTE-NO              PIC X(12).
           05  ROUF-FLEET-REF             PIC X(10).
           05  ROUF-PRIORITY              PIC S9(9) COMP.
           05  ROUF-CONTACT-EMAIL         PIC X(80).
           05  ROUF-TREATY-REF            PIC X(12).
           05  ROUF-VESSEL-NAME           PIC X(40).
           05  ROUF-STATUS-CODE           PIC X(3).
           05  ROUF-PORT-OF-LOADING       PIC X(5).
           05  ROUF-VOYAGE-REF            PIC X(16).
           05  ROUF-FILLER          PIC X(28).
