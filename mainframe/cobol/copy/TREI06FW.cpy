      * ==================================================================
      * COPYBOOK : TREI06FW - AMER1INLAND TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREI06FW.
           05  TREI-REC-TYPE        PIC X(2).
           05  TREI-TREATY-NO             PIC X(12).
           05  TREI-INLAND-REF            PIC X(10).
           05  TREI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TREI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  TREI-CONTACT-EMAIL         PIC X(80).
           05  TREI-CANCELLED-FLAG        PIC X.
           05  TREI-SURVEYOR-REF          PIC X(12).
           05  TREI-SETTLEMENT-DATE       PIC 9(8).
           05  TREI-SETTLEMENT-DATE-R REDEFINES TREI-SETTLEMENT-DATE.
               10  TREI-YYYY  PIC 9(4).
               10  TREI-MM    PIC 99.
               10  TREI-DD    PIC 99.
           05  TREI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  TREI-REMARKS               PIC X(120).
           05  TREI-CREATED-BY            PIC X(12).
           05  TREI-VESSEL-NAME           PIC X(40).
           05  TREI-PERIL-CODE            PIC X(4).
           05  TREI-QUANTITY              PIC S9(9) COMP.
           05  TREI-FILLER          PIC X(36).
