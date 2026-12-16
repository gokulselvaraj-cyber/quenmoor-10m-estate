      * ==================================================================
      * COPYBOOK : EXCF00GD - FLEET EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCF00GD.
           05  EXCF-REC-TYPE        PIC X(2).
           05  EXCF-EXCLUSION-NO          PIC X(12).
           05  EXCF-FLEET-REF             PIC X(12).
           05  EXCF-CANCELLED-FLAG        PIC X.
           05  EXCF-STATUS-CODE           PIC X(3).
           05  EXCF-LIEN-FLAG             PIC X.
           05  EXCF-CREATED-BY            PIC X(12).
           05  EXCF-EXPIRY-DATE           PIC 9(8).
           05  EXCF-EXPIRY-DATE-R REDEFINES EXCF-EXPIRY-DATE.
               10  EXCF-YYYY  PIC 9(4).
               10  EXCF-MM    PIC 99.
               10  EXCF-DD    PIC 99.
           05  EXCF-VESSEL-NAME           PIC X(40).
           05  EXCF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCF-LINE-COUNT            PIC S9(9) COMP.
           05  EXCF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXCF-FILLER          PIC X(29).
