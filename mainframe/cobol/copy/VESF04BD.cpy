      * ==================================================================
      * COPYBOOK : VESF04BD - BALTIC FLEET VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESF04BD.
           05  VESF-REC-TYPE        PIC X(2).
           05  VESF-VESSEL-NO             PIC X(12).
           05  VESF-FLEET-REF             PIC X(12).
           05  VESF-VESSEL-NAME           PIC X(40).
           05  VESF-CREATED-BY            PIC X(12).
           05  VESF-EFFECTIVE-DATE        PIC 9(8).
           05  VESF-EFFECTIVE-DATE-R REDEFINES VESF-EFFECTIVE-DATE.
               10  VESF-YYYY  PIC 9(4).
               10  VESF-MM    PIC 99.
               10  VESF-DD    PIC 99.
           05  VESF-APPROVED-FLAG         PIC X.
           05  VESF-PERIL-CODE            PIC X(4).
           05  VESF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VESF-CONTACT-EMAIL         PIC X(80).
           05  VESF-TREATY-REF            PIC X(12).
           05  VESF-LIEN-FLAG             PIC X.
           05  VESF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  VESF-PRIORITY              PIC S9(9) COMP.
           05  VESF-FILLER          PIC X(17).
