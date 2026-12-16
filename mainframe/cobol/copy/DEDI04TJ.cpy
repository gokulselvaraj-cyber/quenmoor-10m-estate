      * ==================================================================
      * COPYBOOK : DEDI04TJ - LEVANT INLAND DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDI04TJ.
           05  DEDI-REC-TYPE        PIC X(2).
           05  DEDI-DEDUCTIBLE-NO         PIC X(12).
           05  DEDI-INLAND-REF            PIC X(10).
           05  DEDI-TREATY-REF            PIC X(12).
           05  DEDI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEDI-EXPIRY-DATE           PIC 9(8).
           05  DEDI-EXPIRY-DATE-R REDEFINES DEDI-EXPIRY-DATE.
               10  DEDI-YYYY  PIC 9(4).
               10  DEDI-MM    PIC 99.
               10  DEDI-DD    PIC 99.
           05  DEDI-EFFECTIVE-DATE        PIC 9(8).
           05  DEDI-EFFECTIVE-DATE-R REDEFINES DEDI-EFFECTIVE-DATE.
               10  DEDI-YYYY  PIC 9(4).
               10  DEDI-MM    PIC 99.
               10  DEDI-DD    PIC 99.
           05  DEDI-SETTLEMENT-DATE       PIC 9(8).
           05  DEDI-SETTLEMENT-DATE-R REDEFINES DEDI-SETTLEMENT-DATE.
               10  DEDI-YYYY  PIC 9(4).
               10  DEDI-MM    PIC 99.
               10  DEDI-DD    PIC 99.
           05  DEDI-PORT-OF-LOADING       PIC X(5).
           05  DEDI-LINE-COUNT            PIC S9(9) COMP.
           05  DEDI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DEDI-FILLER          PIC X(23).
