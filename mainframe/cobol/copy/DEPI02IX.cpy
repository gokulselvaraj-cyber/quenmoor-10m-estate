      * ==================================================================
      * COPYBOOK : DEPI02IX - NORDIC INLAND DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPI02IX.
           05  DEPI-REC-TYPE        PIC X(2).
           05  DEPI-DEPOT-NO              PIC X(12).
           05  DEPI-INLAND-REF            PIC X(12).
           05  DEPI-PRIORITY              PIC S9(9) COMP.
           05  DEPI-BROKER-REF            PIC X(14).
           05  DEPI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEPI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEPI-VOYAGE-REF            PIC X(16).
           05  DEPI-UPDATED-TS            PIC X(26).
           05  DEPI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEPI-LINE-COUNT            PIC S9(9) COMP.
           05  DEPI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DEPI-FILLER          PIC X(25).
