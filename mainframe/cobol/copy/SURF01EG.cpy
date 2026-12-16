      * ==================================================================
      * COPYBOOK : SURF01EG - APAC FLEET SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURF01EG.
           05  SURF-REC-TYPE        PIC X(2).
           05  SURF-SURVEYOR-NO           PIC X(12).
           05  SURF-FLEET-REF             PIC X(12).
           05  SURF-CREATED-TS            PIC X(26).
           05  SURF-TREATY-REF            PIC X(12).
           05  SURF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SURF-CANCELLED-FLAG        PIC X.
           05  SURF-QUANTITY              PIC S9(9) COMP.
           05  SURF-PRIORITY              PIC S9(9) COMP.
           05  SURF-INSURED-NAME          PIC X(60).
           05  SURF-STATUS-CODE           PIC X(3).
           05  SURF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SURF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SURF-REMARKS               PIC X(120).
           05  SURF-FILLER          PIC X(32).
