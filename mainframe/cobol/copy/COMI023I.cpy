      * ==================================================================
      * COPYBOOK : COMI023I - AMER INLAND COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMI023I.
           05  COMI-REC-TYPE        PIC X(2).
           05  COMI-COMMISSION-NO         PIC X(12).
           05  COMI-INLAND-REF            PIC X(10).
           05  COMI-LIEN-FLAG             PIC X.
           05  COMI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COMI-PRIORITY              PIC S9(9) COMP.
           05  COMI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  COMI-CREATED-BY            PIC X(12).
           05  COMI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COMI-CONTACT-EMAIL         PIC X(80).
           05  COMI-TREATY-REF            PIC X(12).
           05  COMI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COMI-QUANTITY              PIC S9(9) COMP.
           05  COMI-CURRENCY-CODE         PIC X(3).
           05  COMI-CARGO-CLASS           PIC X(4).
           05  COMI-FILLER          PIC X(22).
