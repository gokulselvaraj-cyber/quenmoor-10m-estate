      * ==================================================================
      * COPYBOOK : COMI00FI - INLAND COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMI00FI.
           05  COMI-REC-TYPE        PIC X(2).
           05  COMI-COMMISSION-NO         PIC X(12).
           05  COMI-INLAND-REF            PIC X(16).
           05  COMI-VOYAGE-REF            PIC X(16).
           05  COMI-EXPIRY-DATE           PIC 9(8).
           05  COMI-EXPIRY-DATE-R REDEFINES COMI-EXPIRY-DATE.
               10  COMI-YYYY  PIC 9(4).
               10  COMI-MM    PIC 99.
               10  COMI-DD    PIC 99.
           05  COMI-REMARKS               PIC X(120).
           05  COMI-LIEN-FLAG             PIC X.
           05  COMI-SETTLEMENT-DATE       PIC 9(8).
           05  COMI-SETTLEMENT-DATE-R REDEFINES COMI-SETTLEMENT-DATE.
               10  COMI-YYYY  PIC 9(4).
               10  COMI-MM    PIC 99.
               10  COMI-DD    PIC 99.
           05  COMI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COMI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  COMI-PRIORITY              PIC S9(9) COMP.
           05  COMI-PORT-OF-LOADING       PIC X(5).
           05  COMI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  COMI-VESSEL-NAME           PIC X(40).
           05  COMI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COMI-FILLER          PIC X(22).
