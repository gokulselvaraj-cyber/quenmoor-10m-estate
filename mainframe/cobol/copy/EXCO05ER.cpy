      * ==================================================================
      * COPYBOOK : EXCO05ER - EMEA1OFFSHORE EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCO05ER.
           05  EXCO-REC-TYPE        PIC X(2).
           05  EXCO-EXCESS-NO             PIC X(12).
           05  EXCO-OFFSHORE-REF          PIC X(16).
           05  EXCO-EXPIRY-DATE           PIC 9(8).
           05  EXCO-EXPIRY-DATE-R REDEFINES EXCO-EXPIRY-DATE.
               10  EXCO-YYYY  PIC 9(4).
               10  EXCO-MM    PIC 99.
               10  EXCO-DD    PIC 99.
           05  EXCO-CONTACT-EMAIL         PIC X(80).
           05  EXCO-BROKER-REF            PIC X(14).
           05  EXCO-VESSEL-NAME           PIC X(40).
           05  EXCO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCO-EFFECTIVE-DATE        PIC 9(8).
           05  EXCO-EFFECTIVE-DATE-R REDEFINES EXCO-EFFECTIVE-DATE.
               10  EXCO-YYYY  PIC 9(4).
               10  EXCO-MM    PIC 99.
               10  EXCO-DD    PIC 99.
           05  EXCO-PRIORITY              PIC S9(9) COMP.
           05  EXCO-COUNTRY-CODE          PIC X(2).
           05  EXCO-QUANTITY              PIC S9(9) COMP.
           05  EXCO-STATUS-CODE           PIC X(3).
           05  EXCO-FILLER          PIC X(19).
