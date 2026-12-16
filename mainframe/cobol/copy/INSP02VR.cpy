      * ==================================================================
      * COPYBOOK : INSP02VR - IBERIA PROJECT INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSP02VR.
           05  INSP-REC-TYPE        PIC X(2).
           05  INSP-INSURED-NO            PIC X(12).
           05  INSP-PROJECT-REF           PIC X(10).
           05  INSP-REMARKS               PIC X(120).
           05  INSP-APPROVED-FLAG         PIC X.
           05  INSP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSP-SETTLEMENT-DATE       PIC 9(8).
           05  INSP-SETTLEMENT-DATE-R REDEFINES INSP-SETTLEMENT-DATE.
               10  INSP-YYYY  PIC 9(4).
               10  INSP-MM    PIC 99.
               10  INSP-DD    PIC 99.
           05  INSP-CONTACT-EMAIL         PIC X(80).
           05  INSP-PRIORITY              PIC S9(9) COMP.
           05  INSP-PORT-OF-LOADING       PIC X(5).
           05  INSP-BROKER-REF            PIC X(14).
           05  INSP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSP-FILLER          PIC X(31).
