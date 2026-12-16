      * ==================================================================
      * COPYBOOK : INSB03LG - GULF BROKER INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSB03LG.
           05  INSB-REC-TYPE        PIC X(2).
           05  INSB-INSTALMENT-NO         PIC X(12).
           05  INSB-BROKER-REF            PIC X(12).
           05  INSB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSB-SETTLEMENT-DATE       PIC 9(8).
           05  INSB-SETTLEMENT-DATE-R REDEFINES INSB-SETTLEMENT-DATE.
               10  INSB-YYYY  PIC 9(4).
               10  INSB-MM    PIC 99.
               10  INSB-DD    PIC 99.
           05  INSB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSB-EXPIRY-DATE           PIC 9(8).
           05  INSB-EXPIRY-DATE-R REDEFINES INSB-EXPIRY-DATE.
               10  INSB-YYYY  PIC 9(4).
               10  INSB-MM    PIC 99.
               10  INSB-DD    PIC 99.
           05  INSB-STATUS-CODE           PIC X(3).
           05  INSB-APPROVED-FLAG         PIC X.
           05  INSB-TREATY-REF            PIC X(12).
           05  INSB-CREATED-TS            PIC X(26).
           05  INSB-CREATED-BY            PIC X(12).
           05  INSB-VOYAGE-REF            PIC X(16).
           05  INSB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSB-REMARKS               PIC X(120).
           05  INSB-FILLER          PIC X(20).
