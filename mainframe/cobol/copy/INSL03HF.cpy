      * ==================================================================
      * COPYBOOK : INSL03HF - GULF LIABILITY INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSL03HF.
           05  INSL-REC-TYPE        PIC X(2).
           05  INSL-INSURED-NO            PIC X(12).
           05  INSL-LIABILITY-REF         PIC X(16).
           05  INSL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSL-LINE-COUNT            PIC S9(9) COMP.
           05  INSL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSL-COUNTRY-CODE          PIC X(2).
           05  INSL-SETTLEMENT-DATE       PIC 9(8).
           05  INSL-SETTLEMENT-DATE-R REDEFINES INSL-SETTLEMENT-DATE.
               10  INSL-YYYY  PIC 9(4).
               10  INSL-MM    PIC 99.
               10  INSL-DD    PIC 99.
           05  INSL-STATUS-CODE           PIC X(3).
           05  INSL-FILLER          PIC X(19).
