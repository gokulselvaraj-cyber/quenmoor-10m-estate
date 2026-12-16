      * ==================================================================
      * COPYBOOK : INCF0381 - IBERIA FLEET INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCF0381.
           05  INCF-REC-TYPE        PIC X(2).
           05  INCF-INCIDENT-NO           PIC X(12).
           05  INCF-FLEET-REF             PIC X(16).
           05  INCF-APPROVED-FLAG         PIC X.
           05  INCF-PRIORITY              PIC S9(9) COMP.
           05  INCF-REMARKS               PIC X(120).
           05  INCF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INCF-COUNTRY-CODE          PIC X(2).
           05  INCF-TREATY-REF            PIC X(12).
           05  INCF-UPDATED-TS            PIC X(26).
           05  INCF-CONTACT-EMAIL         PIC X(80).
           05  INCF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INCF-STATUS-CODE           PIC X(3).
           05  INCF-SETTLEMENT-DATE       PIC 9(8).
           05  INCF-SETTLEMENT-DATE-R REDEFINES INCF-SETTLEMENT-DATE.
               10  INCF-YYYY  PIC 9(4).
               10  INCF-MM    PIC 99.
               10  INCF-DD    PIC 99.
           05  INCF-FILLER          PIC X(17).
