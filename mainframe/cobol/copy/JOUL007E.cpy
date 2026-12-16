      * ==================================================================
      * COPYBOOK : JOUL007E - LIABILITY JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUL007E.
           05  JOUL-REC-TYPE        PIC X(2).
           05  JOUL-JOURNAL-NO            PIC X(12).
           05  JOUL-LIABILITY-REF         PIC X(10).
           05  JOUL-EXPIRY-DATE           PIC 9(8).
           05  JOUL-EXPIRY-DATE-R REDEFINES JOUL-EXPIRY-DATE.
               10  JOUL-YYYY  PIC 9(4).
               10  JOUL-MM    PIC 99.
               10  JOUL-DD    PIC 99.
           05  JOUL-VESSEL-NAME           PIC X(40).
           05  JOUL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUL-CONTACT-EMAIL         PIC X(80).
           05  JOUL-CANCELLED-FLAG        PIC X.
           05  JOUL-TREATY-REF            PIC X(12).
           05  JOUL-VOYAGE-REF            PIC X(16).
           05  JOUL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  JOUL-FILLER          PIC X(18).
