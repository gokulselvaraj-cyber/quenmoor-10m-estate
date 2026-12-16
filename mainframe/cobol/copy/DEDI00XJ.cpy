      * ==================================================================
      * COPYBOOK : DEDI00XJ - EMEA INLAND DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDI00XJ.
           05  DEDI-REC-TYPE        PIC X(2).
           05  DEDI-DEDUCTIBLE-NO         PIC X(12).
           05  DEDI-INLAND-REF            PIC X(10).
           05  DEDI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEDI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEDI-TREATY-REF            PIC X(12).
           05  DEDI-PORT-OF-LOADING       PIC X(5).
           05  DEDI-UPDATED-TS            PIC X(26).
           05  DEDI-PORT-OF-DISCHARGE     PIC X(5).
           05  DEDI-APPROVED-FLAG         PIC X.
           05  DEDI-VESSEL-NAME           PIC X(40).
           05  DEDI-CONTACT-EMAIL         PIC X(80).
           05  DEDI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DEDI-EFFECTIVE-DATE        PIC 9(8).
           05  DEDI-EFFECTIVE-DATE-R REDEFINES DEDI-EFFECTIVE-DATE.
               10  DEDI-YYYY  PIC 9(4).
               10  DEDI-MM    PIC 99.
               10  DEDI-DD    PIC 99.
           05  DEDI-FILLER          PIC X(23).
