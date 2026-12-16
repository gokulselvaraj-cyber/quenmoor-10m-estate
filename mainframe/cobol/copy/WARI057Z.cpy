      * ==================================================================
      * COPYBOOK : WARI057Z - EMEA1INLAND WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARI057Z.
           05  WARI-REC-TYPE        PIC X(2).
           05  WARI-WARRANTY-NO           PIC X(12).
           05  WARI-INLAND-REF            PIC X(12).
           05  WARI-PORT-OF-LOADING       PIC X(5).
           05  WARI-REMARKS               PIC X(120).
           05  WARI-TREATY-REF            PIC X(12).
           05  WARI-LIEN-FLAG             PIC X.
           05  WARI-BROKER-REF            PIC X(14).
           05  WARI-PRIORITY              PIC S9(9) COMP.
           05  WARI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  WARI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  WARI-VOYAGE-REF            PIC X(16).
           05  WARI-SETTLEMENT-DATE       PIC 9(8).
           05  WARI-SETTLEMENT-DATE-R REDEFINES WARI-SETTLEMENT-DATE.
               10  WARI-YYYY  PIC 9(4).
               10  WARI-MM    PIC 99.
               10  WARI-DD    PIC 99.
           05  WARI-FILLER          PIC X(39).
