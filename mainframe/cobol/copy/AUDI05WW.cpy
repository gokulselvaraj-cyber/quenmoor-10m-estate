      * ==================================================================
      * COPYBOOK : AUDI05WW - APAC1INLAND AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDI05WW.
           05  AUDI-REC-TYPE        PIC X(2).
           05  AUDI-AUDIT-NO              PIC X(12).
           05  AUDI-INLAND-REF            PIC X(10).
           05  AUDI-BROKER-REF            PIC X(14).
           05  AUDI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  AUDI-STATUS-CODE           PIC X(3).
           05  AUDI-QUANTITY              PIC S9(9) COMP.
           05  AUDI-CONTACT-EMAIL         PIC X(80).
           05  AUDI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  AUDI-SETTLEMENT-DATE       PIC 9(8).
           05  AUDI-SETTLEMENT-DATE-R REDEFINES AUDI-SETTLEMENT-DATE.
               10  AUDI-YYYY  PIC 9(4).
               10  AUDI-MM    PIC 99.
               10  AUDI-DD    PIC 99.
           05  AUDI-CREATED-BY            PIC X(12).
           05  AUDI-VOYAGE-REF            PIC X(16).
           05  AUDI-CANCELLED-FLAG        PIC X.
           05  AUDI-SURVEYOR-REF          PIC X(12).
           05  AUDI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  AUDI-FILLER          PIC X(24).
