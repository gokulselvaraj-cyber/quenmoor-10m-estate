      * ==================================================================
      * COPYBOOK : INSL005F - LIABILITY INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSL005F.
           05  INSL-REC-TYPE        PIC X(2).
           05  INSL-INSURED-NO            PIC X(12).
           05  INSL-LIABILITY-REF         PIC X(16).
           05  INSL-STATUS-CODE           PIC X(3).
           05  INSL-TREATY-REF            PIC X(12).
           05  INSL-LINE-COUNT            PIC S9(9) COMP.
           05  INSL-LIEN-FLAG             PIC X.
           05  INSL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSL-CREATED-BY            PIC X(12).
           05  INSL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSL-CURRENCY-CODE         PIC X(3).
           05  INSL-FILLER          PIC X(19).
