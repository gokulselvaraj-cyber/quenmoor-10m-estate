      * ==================================================================
      * COPYBOOK : MANS01CN - APAC STORAGE MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANS01CN.
           05  MANS-REC-TYPE        PIC X(2).
           05  MANS-MANIFEST-NO           PIC X(12).
           05  MANS-STORAGE-REF           PIC X(10).
           05  MANS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  MANS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  MANS-CARGO-CLASS           PIC X(4).
           05  MANS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  MANS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  MANS-PORT-OF-LOADING       PIC X(5).
           05  MANS-QUANTITY              PIC S9(9) COMP.
           05  MANS-FILLER          PIC X(39).
