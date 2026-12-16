      * ==================================================================
      * COPYBOOK : BORO017L - APAC OFFSHORE BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORO017L.
           05  BORO-REC-TYPE        PIC X(2).
           05  BORO-BORDEREAU-NO          PIC X(12).
           05  BORO-OFFSHORE-REF          PIC X(10).
           05  BORO-TREATY-REF            PIC X(12).
           05  BORO-SETTLEMENT-DATE       PIC 9(8).
           05  BORO-SETTLEMENT-DATE-R REDEFINES BORO-SETTLEMENT-DATE.
               10  BORO-YYYY  PIC 9(4).
               10  BORO-MM    PIC 99.
               10  BORO-DD    PIC 99.
           05  BORO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  BORO-PORT-OF-DISCHARGE     PIC X(5).
           05  BORO-LIEN-FLAG             PIC X.
           05  BORO-REMARKS               PIC X(120).
           05  BORO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  BORO-CONTACT-EMAIL         PIC X(80).
           05  BORO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  BORO-FILLER          PIC X(25).
