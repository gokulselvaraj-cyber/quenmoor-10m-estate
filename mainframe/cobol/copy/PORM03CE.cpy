      * ==================================================================
      * COPYBOOK : PORM03CE - GULF MARINE PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORM03CE.
           05  PORM-REC-TYPE        PIC X(2).
           05  PORM-PORT-NO               PIC X(12).
           05  PORM-MARINE-REF            PIC X(10).
           05  PORM-PORT-OF-DISCHARGE     PIC X(5).
           05  PORM-CREATED-BY            PIC X(12).
           05  PORM-VESSEL-NAME           PIC X(40).
           05  PORM-TREATY-REF            PIC X(12).
           05  PORM-SURVEYOR-REF          PIC X(12).
           05  PORM-APPROVED-FLAG         PIC X.
           05  PORM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PORM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORM-STATUS-CODE           PIC X(3).
           05  PORM-LIEN-FLAG             PIC X.
           05  PORM-REMARKS               PIC X(120).
           05  PORM-VOYAGE-REF            PIC X(16).
           05  PORM-FILLER          PIC X(30).
