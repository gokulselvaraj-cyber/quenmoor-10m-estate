      * ==================================================================
      * COPYBOOK : TREI07JW - IBERIA1INLAND TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREI07JW.
           05  TREI-REC-TYPE        PIC X(2).
           05  TREI-TREATY-NO             PIC X(12).
           05  TREI-INLAND-REF            PIC X(10).
           05  TREI-SURVEYOR-REF          PIC X(12).
           05  TREI-EXPIRY-DATE           PIC 9(8).
           05  TREI-EXPIRY-DATE-R REDEFINES TREI-EXPIRY-DATE.
               10  TREI-YYYY  PIC 9(4).
               10  TREI-MM    PIC 99.
               10  TREI-DD    PIC 99.
           05  TREI-CREATED-BY            PIC X(12).
           05  TREI-CONTACT-EMAIL         PIC X(80).
           05  TREI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TREI-PRIORITY              PIC S9(9) COMP.
           05  TREI-VOYAGE-REF            PIC X(16).
           05  TREI-COUNTRY-CODE          PIC X(2).
           05  TREI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TREI-FILLER          PIC X(36).
