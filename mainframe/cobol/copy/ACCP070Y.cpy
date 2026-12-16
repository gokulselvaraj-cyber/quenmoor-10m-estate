      * ==================================================================
      * COPYBOOK : ACCP070Y - NORDIC1PROJECT ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCP070Y.
           05  ACCP-REC-TYPE        PIC X(2).
           05  ACCP-ACCUMULATION-NO       PIC X(12).
           05  ACCP-PROJECT-REF           PIC X(16).
           05  ACCP-CREATED-TS            PIC X(26).
           05  ACCP-EFFECTIVE-DATE        PIC 9(8).
           05  ACCP-EFFECTIVE-DATE-R REDEFINES ACCP-EFFECTIVE-DATE.
               10  ACCP-YYYY  PIC 9(4).
               10  ACCP-MM    PIC 99.
               10  ACCP-DD    PIC 99.
           05  ACCP-CONTACT-EMAIL         PIC X(80).
           05  ACCP-UPDATED-TS            PIC X(26).
           05  ACCP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCP-PORT-OF-DISCHARGE     PIC X(5).
           05  ACCP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCP-STATUS-CODE           PIC X(3).
           05  ACCP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ACCP-APPROVED-FLAG         PIC X.
           05  ACCP-FILLER          PIC X(26).
