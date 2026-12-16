      * ==================================================================
      * COPYBOOK : PAYO00BS - OFFSHORE PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYO00BS.
           05  PAYO-REC-TYPE        PIC X(2).
           05  PAYO-PAYMENT-NO            PIC X(12).
           05  PAYO-OFFSHORE-REF          PIC X(16).
           05  PAYO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PAYO-LINE-COUNT            PIC S9(9) COMP.
           05  PAYO-INSURED-NAME          PIC X(60).
           05  PAYO-VOYAGE-REF            PIC X(16).
           05  PAYO-TREATY-REF            PIC X(12).
           05  PAYO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYO-CARGO-CLASS           PIC X(4).
           05  PAYO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PAYO-QUANTITY              PIC S9(9) COMP.
           05  PAYO-APPROVED-FLAG         PIC X.
           05  PAYO-SURVEYOR-REF          PIC X(12).
           05  PAYO-EXPIRY-DATE           PIC 9(8).
           05  PAYO-EXPIRY-DATE-R REDEFINES PAYO-EXPIRY-DATE.
               10  PAYO-YYYY  PIC 9(4).
               10  PAYO-MM    PIC 99.
               10  PAYO-DD    PIC 99.
           05  PAYO-FILLER          PIC X(32).
