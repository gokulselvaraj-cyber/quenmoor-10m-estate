      * ==================================================================
      * COPYBOOK : REFH0477 - BALTIC HULL REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFH0477.
           05  REFH-REC-TYPE        PIC X(2).
           05  REFH-REFERRAL-NO           PIC X(12).
           05  REFH-HULL-REF              PIC X(12).
           05  REFH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  REFH-SURVEYOR-REF          PIC X(12).
           05  REFH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  REFH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  REFH-APPROVED-FLAG         PIC X.
           05  REFH-PERIL-CODE            PIC X(4).
           05  REFH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  REFH-CANCELLED-FLAG        PIC X.
           05  REFH-TREATY-REF            PIC X(12).
           05  REFH-EFFECTIVE-DATE        PIC 9(8).
           05  REFH-EFFECTIVE-DATE-R REDEFINES REFH-EFFECTIVE-DATE.
               10  REFH-YYYY  PIC 9(4).
               10  REFH-MM    PIC 99.
               10  REFH-DD    PIC 99.
           05  REFH-REMARKS               PIC X(120).
           05  REFH-VESSEL-NAME           PIC X(40).
           05  REFH-FILLER          PIC X(35).
