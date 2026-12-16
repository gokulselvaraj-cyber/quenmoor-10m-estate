      * ==================================================================
      * COPYBOOK : ADJM03X2 - BALTIC MARINE ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJM03X2.
           05  ADJM-REC-TYPE        PIC X(2).
           05  ADJM-ADJUSTER-NO           PIC X(12).
           05  ADJM-MARINE-REF            PIC X(16).
           05  ADJM-LIEN-FLAG             PIC X.
           05  ADJM-UPDATED-TS            PIC X(26).
           05  ADJM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ADJM-EXPIRY-DATE           PIC 9(8).
           05  ADJM-EXPIRY-DATE-R REDEFINES ADJM-EXPIRY-DATE.
               10  ADJM-YYYY  PIC 9(4).
               10  ADJM-MM    PIC 99.
               10  ADJM-DD    PIC 99.
           05  ADJM-PRIORITY              PIC S9(9) COMP.
           05  ADJM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ADJM-CANCELLED-FLAG        PIC X.
           05  ADJM-FILLER          PIC X(30).
