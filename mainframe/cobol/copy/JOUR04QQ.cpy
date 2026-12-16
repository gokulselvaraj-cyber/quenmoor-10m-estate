      * ==================================================================
      * COPYBOOK : JOUR04QQ - LEVANT REINSURANCE JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUR04QQ.
           05  JOUR-REC-TYPE        PIC X(2).
           05  JOUR-JOURNAL-NO            PIC X(12).
           05  JOUR-REINSURANCE-REF       PIC X(12).
           05  JOUR-SURVEYOR-REF          PIC X(12).
           05  JOUR-TREATY-REF            PIC X(12).
           05  JOUR-SETTLEMENT-DATE       PIC 9(8).
           05  JOUR-SETTLEMENT-DATE-R REDEFINES JOUR-SETTLEMENT-DATE.
               10  JOUR-YYYY  PIC 9(4).
               10  JOUR-MM    PIC 99.
               10  JOUR-DD    PIC 99.
           05  JOUR-VESSEL-NAME           PIC X(40).
           05  JOUR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  JOUR-BROKER-REF            PIC X(14).
           05  JOUR-QUANTITY              PIC S9(9) COMP.
           05  JOUR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUR-COUNTRY-CODE          PIC X(2).
           05  JOUR-STATUS-CODE           PIC X(3).
           05  JOUR-UPDATED-TS            PIC X(26).
           05  JOUR-LINE-COUNT            PIC S9(9) COMP.
           05  JOUR-FILLER          PIC X(18).
