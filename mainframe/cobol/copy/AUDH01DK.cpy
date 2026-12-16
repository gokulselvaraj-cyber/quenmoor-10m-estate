      * ==================================================================
      * COPYBOOK : AUDH01DK - APAC HULL AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDH01DK.
           05  AUDH-REC-TYPE        PIC X(2).
           05  AUDH-AUDIT-NO              PIC X(12).
           05  AUDH-HULL-REF              PIC X(10).
           05  AUDH-PORT-OF-DISCHARGE     PIC X(5).
           05  AUDH-CURRENCY-CODE         PIC X(3).
           05  AUDH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  AUDH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  AUDH-LIEN-FLAG             PIC X.
           05  AUDH-CARGO-CLASS           PIC X(4).
           05  AUDH-PRIORITY              PIC S9(9) COMP.
           05  AUDH-PORT-OF-LOADING       PIC X(5).
           05  AUDH-UPDATED-TS            PIC X(26).
           05  AUDH-FILLER          PIC X(24).
