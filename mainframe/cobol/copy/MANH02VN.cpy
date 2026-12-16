      * ==================================================================
      * COPYBOOK : MANH02VN - IBERIA HULL MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANH02VN.
           05  MANH-REC-TYPE        PIC X(2).
           05  MANH-MANIFEST-NO           PIC X(12).
           05  MANH-HULL-REF              PIC X(16).
           05  MANH-APPROVED-FLAG         PIC X.
           05  MANH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  MANH-STATUS-CODE           PIC X(3).
           05  MANH-EFFECTIVE-DATE        PIC 9(8).
           05  MANH-EFFECTIVE-DATE-R REDEFINES MANH-EFFECTIVE-DATE.
               10  MANH-YYYY  PIC 9(4).
               10  MANH-MM    PIC 99.
               10  MANH-DD    PIC 99.
           05  MANH-CREATED-BY            PIC X(12).
           05  MANH-CARGO-CLASS           PIC X(4).
           05  MANH-CONTACT-EMAIL         PIC X(80).
           05  MANH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  MANH-VOYAGE-REF            PIC X(16).
           05  MANH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  MANH-BROKER-REF            PIC X(14).
           05  MANH-QUANTITY              PIC S9(9) COMP.
           05  MANH-FILLER          PIC X(27).
