      * ==================================================================
      * COPYBOOK : CLAL06CD - AMER1LIABILITY CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAL06CD.
           05  CLAL-REC-TYPE        PIC X(2).
           05  CLAL-CLAIM-NO              PIC X(12).
           05  CLAL-LIABILITY-REF         PIC X(12).
           05  CLAL-CANCELLED-FLAG        PIC X.
           05  CLAL-PORT-OF-LOADING       PIC X(5).
           05  CLAL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CLAL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CLAL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CLAL-REMARKS               PIC X(120).
           05  CLAL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CLAL-SURVEYOR-REF          PIC X(12).
           05  CLAL-PORT-OF-DISCHARGE     PIC X(5).
           05  CLAL-LIEN-FLAG             PIC X.
           05  CLAL-APPROVED-FLAG         PIC X.
           05  CLAL-QUANTITY              PIC S9(9) COMP.
           05  CLAL-FILLER          PIC X(29).
