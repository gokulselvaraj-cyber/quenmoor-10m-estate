      * ==================================================================
      * COPYBOOK : CLAI03ZD - BALTIC INLAND CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAI03ZD.
           05  CLAI-REC-TYPE        PIC X(2).
           05  CLAI-CLAIM-NO              PIC X(12).
           05  CLAI-INLAND-REF            PIC X(10).
           05  CLAI-LIEN-FLAG             PIC X.
           05  CLAI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAI-CONTACT-EMAIL         PIC X(80).
           05  CLAI-PORT-OF-LOADING       PIC X(5).
           05  CLAI-SETTLEMENT-DATE       PIC 9(8).
           05  CLAI-SETTLEMENT-DATE-R REDEFINES CLAI-SETTLEMENT-DATE.
               10  CLAI-YYYY  PIC 9(4).
               10  CLAI-MM    PIC 99.
               10  CLAI-DD    PIC 99.
           05  CLAI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CLAI-APPROVED-FLAG         PIC X.
           05  CLAI-FILLER          PIC X(17).
