      * ==================================================================
      * COPYBOOK : DEPI01YX - AMER INLAND DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPI01YX.
           05  DEPI-REC-TYPE        PIC X(2).
           05  DEPI-DEPOT-NO              PIC X(12).
           05  DEPI-INLAND-REF            PIC X(10).
           05  DEPI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DEPI-VESSEL-NAME           PIC X(40).
           05  DEPI-PORT-OF-DISCHARGE     PIC X(5).
           05  DEPI-PERIL-CODE            PIC X(4).
           05  DEPI-CONTACT-EMAIL         PIC X(80).
           05  DEPI-SETTLEMENT-DATE       PIC 9(8).
           05  DEPI-SETTLEMENT-DATE-R REDEFINES DEPI-SETTLEMENT-DATE.
               10  DEPI-YYYY  PIC 9(4).
               10  DEPI-MM    PIC 99.
               10  DEPI-DD    PIC 99.
           05  DEPI-PORT-OF-LOADING       PIC X(5).
           05  DEPI-FILLER          PIC X(25).
