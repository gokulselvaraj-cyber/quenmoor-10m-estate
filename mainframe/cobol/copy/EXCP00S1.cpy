      * ==================================================================
      * COPYBOOK : EXCP00S1 - EMEA PROJECT EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCP00S1.
           05  EXCP-REC-TYPE        PIC X(2).
           05  EXCP-EXCLUSION-NO          PIC X(12).
           05  EXCP-PROJECT-REF           PIC X(16).
           05  EXCP-UPDATED-TS            PIC X(26).
           05  EXCP-SURVEYOR-REF          PIC X(12).
           05  EXCP-PORT-OF-DISCHARGE     PIC X(5).
           05  EXCP-CURRENCY-CODE         PIC X(3).
           05  EXCP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXCP-LINE-COUNT            PIC S9(9) COMP.
           05  EXCP-LIEN-FLAG             PIC X.
           05  EXCP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCP-CONTACT-EMAIL         PIC X(80).
           05  EXCP-EXPIRY-DATE           PIC 9(8).
           05  EXCP-EXPIRY-DATE-R REDEFINES EXCP-EXPIRY-DATE.
               10  EXCP-YYYY  PIC 9(4).
               10  EXCP-MM    PIC 99.
               10  EXCP-DD    PIC 99.
           05  EXCP-TREATY-REF            PIC X(12).
           05  EXCP-FILLER          PIC X(17).
