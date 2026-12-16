      * ==================================================================
      * COPYBOOK : WARH00ON - EMEA HULL WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARH00ON.
           05  WARH-REC-TYPE        PIC X(2).
           05  WARH-WARRANTY-NO           PIC X(12).
           05  WARH-HULL-REF              PIC X(16).
           05  WARH-VOYAGE-REF            PIC X(16).
           05  WARH-PERIL-CODE            PIC X(4).
           05  WARH-PORT-OF-LOADING       PIC X(5).
           05  WARH-QUANTITY              PIC S9(9) COMP.
           05  WARH-SURVEYOR-REF          PIC X(12).
           05  WARH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  WARH-VESSEL-NAME           PIC X(40).
           05  WARH-FILLER          PIC X(39).
