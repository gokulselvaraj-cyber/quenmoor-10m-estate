      * ==================================================================
      * COPYBOOK : LEDH03CP - GULF HULL LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDH03CP.
           05  LEDH-REC-TYPE        PIC X(2).
           05  LEDH-LEDGER-NO             PIC X(12).
           05  LEDH-HULL-REF              PIC X(10).
           05  LEDH-TREATY-REF            PIC X(12).
           05  LEDH-CONTACT-EMAIL         PIC X(80).
           05  LEDH-STATUS-CODE           PIC X(3).
           05  LEDH-CREATED-BY            PIC X(12).
           05  LEDH-QUANTITY              PIC S9(9) COMP.
           05  LEDH-REMARKS               PIC X(120).
           05  LEDH-BROKER-REF            PIC X(14).
           05  LEDH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LEDH-UPDATED-TS            PIC X(26).
           05  LEDH-FILLER          PIC X(17).
