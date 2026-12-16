      * ==================================================================
      * COPYBOOK : EXCF04CD - BALTIC FLEET EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCF04CD.
           05  EXCF-REC-TYPE        PIC X(2).
           05  EXCF-EXCLUSION-NO          PIC X(12).
           05  EXCF-FLEET-REF             PIC X(16).
           05  EXCF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCF-LIEN-FLAG             PIC X.
           05  EXCF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXCF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCF-EXPIRY-DATE           PIC 9(8).
           05  EXCF-EXPIRY-DATE-R REDEFINES EXCF-EXPIRY-DATE.
               10  EXCF-YYYY  PIC 9(4).
               10  EXCF-MM    PIC 99.
               10  EXCF-DD    PIC 99.
           05  EXCF-PRIORITY              PIC S9(9) COMP.
           05  EXCF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXCF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXCF-VESSEL-NAME           PIC X(40).
           05  EXCF-UPDATED-TS            PIC X(26).
           05  EXCF-FILLER          PIC X(29).
