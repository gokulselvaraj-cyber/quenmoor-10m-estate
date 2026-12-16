      * ==================================================================
      * COPYBOOK : TREI06ZW - NORDIC1INLAND TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREI06ZW.
           05  TREI-REC-TYPE        PIC X(2).
           05  TREI-TREATY-NO             PIC X(12).
           05  TREI-INLAND-REF            PIC X(16).
           05  TREI-EFFECTIVE-DATE        PIC 9(8).
           05  TREI-EFFECTIVE-DATE-R REDEFINES TREI-EFFECTIVE-DATE.
               10  TREI-YYYY  PIC 9(4).
               10  TREI-MM    PIC 99.
               10  TREI-DD    PIC 99.
           05  TREI-PRIORITY              PIC S9(9) COMP.
           05  TREI-LIEN-FLAG             PIC X.
           05  TREI-VESSEL-NAME           PIC X(40).
           05  TREI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TREI-CANCELLED-FLAG        PIC X.
           05  TREI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  TREI-TREATY-REF            PIC X(12).
           05  TREI-QUANTITY              PIC S9(9) COMP.
           05  TREI-FILLER          PIC X(36).
