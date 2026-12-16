      * ==================================================================
      * COPYBOOK : ENDS05IH - EMEA1STORAGE ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDS05IH.
           05  ENDS-REC-TYPE        PIC X(2).
           05  ENDS-ENDORSEMENT-NO        PIC X(12).
           05  ENDS-STORAGE-REF           PIC X(12).
           05  ENDS-VESSEL-NAME           PIC X(40).
           05  ENDS-LINE-COUNT            PIC S9(9) COMP.
           05  ENDS-CREATED-BY            PIC X(12).
           05  ENDS-PORT-OF-DISCHARGE     PIC X(5).
           05  ENDS-BROKER-REF            PIC X(14).
           05  ENDS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ENDS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ENDS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ENDS-EFFECTIVE-DATE        PIC 9(8).
           05  ENDS-EFFECTIVE-DATE-R REDEFINES ENDS-EFFECTIVE-DATE.
               10  ENDS-YYYY  PIC 9(4).
               10  ENDS-MM    PIC 99.
               10  ENDS-DD    PIC 99.
           05  ENDS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDS-FILLER          PIC X(33).
