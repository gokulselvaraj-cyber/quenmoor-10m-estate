      * ==================================================================
      * COPYBOOK : ROUH04IO - LEVANT HULL ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUH04IO.
           05  ROUH-REC-TYPE        PIC X(2).
           05  ROUH-ROUTE-NO              PIC X(12).
           05  ROUH-HULL-REF              PIC X(16).
           05  ROUH-CREATED-BY            PIC X(12).
           05  ROUH-CANCELLED-FLAG        PIC X.
           05  ROUH-COUNTRY-CODE          PIC X(2).
           05  ROUH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ROUH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ROUH-VESSEL-NAME           PIC X(40).
           05  ROUH-LIEN-FLAG             PIC X.
           05  ROUH-UPDATED-TS            PIC X(26).
           05  ROUH-LINE-COUNT            PIC S9(9) COMP.
           05  ROUH-FILLER          PIC X(16).
