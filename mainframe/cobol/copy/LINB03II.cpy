      * ==================================================================
      * COPYBOOK : LINB03II - GULF BROKER LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINB03II.
           05  LINB-REC-TYPE        PIC X(2).
           05  LINB-LINESLIP-NO           PIC X(12).
           05  LINB-BROKER-REF            PIC X(16).
           05  LINB-APPROVED-FLAG         PIC X.
           05  LINB-CONTACT-EMAIL         PIC X(80).
           05  LINB-SETTLEMENT-DATE       PIC 9(8).
           05  LINB-SETTLEMENT-DATE-R REDEFINES LINB-SETTLEMENT-DATE.
               10  LINB-YYYY  PIC 9(4).
               10  LINB-MM    PIC 99.
               10  LINB-DD    PIC 99.
           05  LINB-CREATED-BY            PIC X(12).
           05  LINB-EFFECTIVE-DATE        PIC 9(8).
           05  LINB-EFFECTIVE-DATE-R REDEFINES LINB-EFFECTIVE-DATE.
               10  LINB-YYYY  PIC 9(4).
               10  LINB-MM    PIC 99.
               10  LINB-DD    PIC 99.
           05  LINB-LIEN-FLAG             PIC X.
           05  LINB-PRIORITY              PIC S9(9) COMP.
           05  LINB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LINB-FILLER          PIC X(34).
