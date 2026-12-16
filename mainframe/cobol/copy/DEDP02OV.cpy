      * ==================================================================
      * COPYBOOK : DEDP02OV - NORDIC PROJECT DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDP02OV.
           05  DEDP-REC-TYPE        PIC X(2).
           05  DEDP-DEDUCTIBLE-NO         PIC X(12).
           05  DEDP-PROJECT-REF           PIC X(10).
           05  DEDP-CREATED-BY            PIC X(12).
           05  DEDP-PORT-OF-LOADING       PIC X(5).
           05  DEDP-PRIORITY              PIC S9(9) COMP.
           05  DEDP-LINE-COUNT            PIC S9(9) COMP.
           05  DEDP-BROKER-REF            PIC X(14).
           05  DEDP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DEDP-LIEN-FLAG             PIC X.
           05  DEDP-VESSEL-NAME           PIC X(40).
           05  DEDP-SETTLEMENT-DATE       PIC 9(8).
           05  DEDP-SETTLEMENT-DATE-R REDEFINES DEDP-SETTLEMENT-DATE.
               10  DEDP-YYYY  PIC 9(4).
               10  DEDP-MM    PIC 99.
               10  DEDP-DD    PIC 99.
           05  DEDP-TREATY-REF            PIC X(12).
           05  DEDP-FILLER          PIC X(23).
