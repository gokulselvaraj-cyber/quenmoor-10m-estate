      * ==================================================================
      * COPYBOOK : JOUF00Y2 - EMEA FLEET JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUF00Y2.
           05  JOUF-REC-TYPE        PIC X(2).
           05  JOUF-JOURNAL-NO            PIC X(12).
           05  JOUF-FLEET-REF             PIC X(16).
           05  JOUF-EXPIRY-DATE           PIC 9(8).
           05  JOUF-EXPIRY-DATE-R REDEFINES JOUF-EXPIRY-DATE.
               10  JOUF-YYYY  PIC 9(4).
               10  JOUF-MM    PIC 99.
               10  JOUF-DD    PIC 99.
           05  JOUF-STATUS-CODE           PIC X(3).
           05  JOUF-CARGO-CLASS           PIC X(4).
           05  JOUF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  JOUF-VOYAGE-REF            PIC X(16).
           05  JOUF-APPROVED-FLAG         PIC X.
           05  JOUF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  JOUF-COUNTRY-CODE          PIC X(2).
           05  JOUF-FILLER          PIC X(18).
