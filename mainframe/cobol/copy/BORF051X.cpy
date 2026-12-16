      * ==================================================================
      * COPYBOOK : BORF051X - EMEA1FLEET BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORF051X.
           05  BORF-REC-TYPE        PIC X(2).
           05  BORF-BORDEREAU-NO          PIC X(12).
           05  BORF-FLEET-REF             PIC X(12).
           05  BORF-TREATY-REF            PIC X(12).
           05  BORF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  BORF-SETTLEMENT-DATE       PIC 9(8).
           05  BORF-SETTLEMENT-DATE-R REDEFINES BORF-SETTLEMENT-DATE.
               10  BORF-YYYY  PIC 9(4).
               10  BORF-MM    PIC 99.
               10  BORF-DD    PIC 99.
           05  BORF-CANCELLED-FLAG        PIC X.
           05  BORF-CONTACT-EMAIL         PIC X(80).
           05  BORF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  BORF-PRIORITY              PIC S9(9) COMP.
           05  BORF-FILLER          PIC X(37).
