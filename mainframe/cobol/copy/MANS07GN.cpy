      * ==================================================================
      * COPYBOOK : MANS07GN - IBERIA1STORAGE MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANS07GN.
           05  MANS-REC-TYPE        PIC X(2).
           05  MANS-MANIFEST-NO           PIC X(12).
           05  MANS-STORAGE-REF           PIC X(12).
           05  MANS-BROKER-REF            PIC X(14).
           05  MANS-CURRENCY-CODE         PIC X(3).
           05  MANS-REMARKS               PIC X(120).
           05  MANS-QUANTITY              PIC S9(9) COMP.
           05  MANS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  MANS-EXPIRY-DATE           PIC 9(8).
           05  MANS-EXPIRY-DATE-R REDEFINES MANS-EXPIRY-DATE.
               10  MANS-YYYY  PIC 9(4).
               10  MANS-MM    PIC 99.
               10  MANS-DD    PIC 99.
           05  MANS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  MANS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  MANS-EFFECTIVE-DATE        PIC 9(8).
           05  MANS-EFFECTIVE-DATE-R REDEFINES MANS-EFFECTIVE-DATE.
               10  MANS-YYYY  PIC 9(4).
               10  MANS-MM    PIC 99.
               10  MANS-DD    PIC 99.
           05  MANS-APPROVED-FLAG         PIC X.
           05  MANS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  MANS-FILLER          PIC X(39).
