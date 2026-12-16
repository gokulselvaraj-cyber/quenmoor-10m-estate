      * ==================================================================
      * COPYBOOK : COMR04JU - LEVANT REINSURANCE COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMR04JU.
           05  COMR-REC-TYPE        PIC X(2).
           05  COMR-COMMISSION-NO         PIC X(12).
           05  COMR-REINSURANCE-REF       PIC X(12).
           05  COMR-COUNTRY-CODE          PIC X(2).
           05  COMR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COMR-CURRENCY-CODE         PIC X(3).
           05  COMR-VOYAGE-REF            PIC X(16).
           05  COMR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COMR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  COMR-VESSEL-NAME           PIC X(40).
           05  COMR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  COMR-LIEN-FLAG             PIC X.
           05  COMR-FILLER          PIC X(34).
