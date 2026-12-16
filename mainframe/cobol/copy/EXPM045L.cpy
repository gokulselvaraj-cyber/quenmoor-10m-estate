      * ==================================================================
      * COPYBOOK : EXPM045L - BALTIC MARINE EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPM045L.
           05  EXPM-REC-TYPE        PIC X(2).
           05  EXPM-EXPOSURE-NO           PIC X(12).
           05  EXPM-MARINE-REF            PIC X(12).
           05  EXPM-TREATY-REF            PIC X(12).
           05  EXPM-PORT-OF-LOADING       PIC X(5).
           05  EXPM-COUNTRY-CODE          PIC X(2).
           05  EXPM-CANCELLED-FLAG        PIC X.
           05  EXPM-CONTACT-EMAIL         PIC X(80).
           05  EXPM-PERIL-CODE            PIC X(4).
           05  EXPM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXPM-VESSEL-NAME           PIC X(40).
           05  EXPM-SURVEYOR-REF          PIC X(12).
           05  EXPM-FILLER          PIC X(25).
