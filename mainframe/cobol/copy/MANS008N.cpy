      * ==================================================================
      * COPYBOOK : MANS008N - STORAGE MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANS008N.
           05  MANS-REC-TYPE        PIC X(2).
           05  MANS-MANIFEST-NO           PIC X(12).
           05  MANS-STORAGE-REF           PIC X(12).
           05  MANS-CARGO-CLASS           PIC X(4).
           05  MANS-SURVEYOR-REF          PIC X(12).
           05  MANS-REMARKS               PIC X(120).
           05  MANS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  MANS-COUNTRY-CODE          PIC X(2).
           05  MANS-QUANTITY              PIC S9(9) COMP.
           05  MANS-CREATED-BY            PIC X(12).
           05  MANS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  MANS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  MANS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  MANS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  MANS-FILLER          PIC X(39).
