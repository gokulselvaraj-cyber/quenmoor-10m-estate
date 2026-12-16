      * ==================================================================
      * COPYBOOK : AUDP0888 - GULF1PROJECT AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDP0888.
           05  AUDP-REC-TYPE        PIC X(2).
           05  AUDP-AUDIT-NO              PIC X(12).
           05  AUDP-PROJECT-REF           PIC X(12).
           05  AUDP-VOYAGE-REF            PIC X(16).
           05  AUDP-CANCELLED-FLAG        PIC X.
           05  AUDP-SETTLEMENT-DATE       PIC 9(8).
           05  AUDP-SETTLEMENT-DATE-R REDEFINES AUDP-SETTLEMENT-DATE.
               10  AUDP-YYYY  PIC 9(4).
               10  AUDP-MM    PIC 99.
               10  AUDP-DD    PIC 99.
           05  AUDP-INSURED-NAME          PIC X(60).
           05  AUDP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  AUDP-CONTACT-EMAIL         PIC X(80).
           05  AUDP-STATUS-CODE           PIC X(3).
           05  AUDP-PORT-OF-DISCHARGE     PIC X(5).
           05  AUDP-QUANTITY              PIC S9(9) COMP.
           05  AUDP-SURVEYOR-REF          PIC X(12).
           05  AUDP-FILLER          PIC X(24).
