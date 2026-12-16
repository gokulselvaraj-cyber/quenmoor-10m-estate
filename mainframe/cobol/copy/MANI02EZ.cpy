      * ==================================================================
      * COPYBOOK : MANI02EZ - NORDIC INLAND MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANI02EZ.
           05  MANI-REC-TYPE        PIC X(2).
           05  MANI-MANIFEST-NO           PIC X(12).
           05  MANI-INLAND-REF            PIC X(12).
           05  MANI-APPROVED-FLAG         PIC X.
           05  MANI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  MANI-BROKER-REF            PIC X(14).
           05  MANI-CREATED-TS            PIC X(26).
           05  MANI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  MANI-LINE-COUNT            PIC S9(9) COMP.
           05  MANI-QUANTITY              PIC S9(9) COMP.
           05  MANI-PRIORITY              PIC S9(9) COMP.
           05  MANI-COUNTRY-CODE          PIC X(2).
           05  MANI-CARGO-CLASS           PIC X(4).
           05  MANI-CREATED-BY            PIC X(12).
           05  MANI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  MANI-FILLER          PIC X(27).
