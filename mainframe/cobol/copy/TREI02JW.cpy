      * ==================================================================
      * COPYBOOK : TREI02JW - NORDIC INLAND TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREI02JW.
           05  TREI-REC-TYPE        PIC X(2).
           05  TREI-TREATY-NO             PIC X(12).
           05  TREI-INLAND-REF            PIC X(12).
           05  TREI-CREATED-BY            PIC X(12).
           05  TREI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  TREI-PORT-OF-DISCHARGE     PIC X(5).
           05  TREI-EXPIRY-DATE           PIC 9(8).
           05  TREI-EXPIRY-DATE-R REDEFINES TREI-EXPIRY-DATE.
               10  TREI-YYYY  PIC 9(4).
               10  TREI-MM    PIC 99.
               10  TREI-DD    PIC 99.
           05  TREI-TREATY-REF            PIC X(12).
           05  TREI-UPDATED-TS            PIC X(26).
           05  TREI-SURVEYOR-REF          PIC X(12).
           05  TREI-APPROVED-FLAG         PIC X.
           05  TREI-INSURED-NAME          PIC X(60).
           05  TREI-FILLER          PIC X(36).
