      * ==================================================================
      * COPYBOOK : MANF06MN - AMER1FLEET MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANF06MN.
           05  MANF-REC-TYPE        PIC X(2).
           05  MANF-MANIFEST-NO           PIC X(12).
           05  MANF-FLEET-REF             PIC X(16).
           05  MANF-SETTLEMENT-DATE       PIC 9(8).
           05  MANF-SETTLEMENT-DATE-R REDEFINES MANF-SETTLEMENT-DATE.
               10  MANF-YYYY  PIC 9(4).
               10  MANF-MM    PIC 99.
               10  MANF-DD    PIC 99.
           05  MANF-TREATY-REF            PIC X(12).
           05  MANF-QUANTITY              PIC S9(9) COMP.
           05  MANF-COUNTRY-CODE          PIC X(2).
           05  MANF-CREATED-TS            PIC X(26).
           05  MANF-LIEN-FLAG             PIC X.
           05  MANF-EFFECTIVE-DATE        PIC 9(8).
           05  MANF-EFFECTIVE-DATE-R REDEFINES MANF-EFFECTIVE-DATE.
               10  MANF-YYYY  PIC 9(4).
               10  MANF-MM    PIC 99.
               10  MANF-DD    PIC 99.
           05  MANF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  MANF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  MANF-SURVEYOR-REF          PIC X(12).
           05  MANF-REMARKS               PIC X(120).
           05  MANF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  MANF-FILLER          PIC X(39).
