      * ==================================================================
      * COPYBOOK : COMR00NU - EMEA REINSURANCE COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMR00NU.
           05  COMR-REC-TYPE        PIC X(2).
           05  COMR-COMMISSION-NO         PIC X(12).
           05  COMR-REINSURANCE-REF       PIC X(10).
           05  COMR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COMR-LIEN-FLAG             PIC X.
           05  COMR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COMR-QUANTITY              PIC S9(9) COMP.
           05  COMR-SURVEYOR-REF          PIC X(12).
           05  COMR-PORT-OF-DISCHARGE     PIC X(5).
           05  COMR-PRIORITY              PIC S9(9) COMP.
           05  COMR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  COMR-PORT-OF-LOADING       PIC X(5).
           05  COMR-FILLER          PIC X(34).
