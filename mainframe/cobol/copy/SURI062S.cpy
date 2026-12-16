      * ==================================================================
      * COPYBOOK : SURI062S - APAC1INLAND SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURI062S.
           05  SURI-REC-TYPE        PIC X(2).
           05  SURI-SURVEYOR-NO           PIC X(12).
           05  SURI-INLAND-REF            PIC X(10).
           05  SURI-VOYAGE-REF            PIC X(16).
           05  SURI-CONTACT-EMAIL         PIC X(80).
           05  SURI-QUANTITY              PIC S9(9) COMP.
           05  SURI-LINE-COUNT            PIC S9(9) COMP.
           05  SURI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SURI-CARGO-CLASS           PIC X(4).
           05  SURI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SURI-PERIL-CODE            PIC X(4).
           05  SURI-FILLER          PIC X(20).
