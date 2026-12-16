      * ==================================================================
      * COPYBOOK : BORO06RL - NORDIC1OFFSHORE BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORO06RL.
           05  BORO-REC-TYPE        PIC X(2).
           05  BORO-BORDEREAU-NO          PIC X(12).
           05  BORO-OFFSHORE-REF          PIC X(10).
           05  BORO-PERIL-CODE            PIC X(4).
           05  BORO-EXPIRY-DATE           PIC 9(8).
           05  BORO-EXPIRY-DATE-R REDEFINES BORO-EXPIRY-DATE.
               10  BORO-YYYY  PIC 9(4).
               10  BORO-MM    PIC 99.
               10  BORO-DD    PIC 99.
           05  BORO-BROKER-REF            PIC X(14).
           05  BORO-CREATED-BY            PIC X(12).
           05  BORO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BORO-LIEN-FLAG             PIC X.
           05  BORO-VESSEL-NAME           PIC X(40).
           05  BORO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  BORO-PRIORITY              PIC S9(9) COMP.
           05  BORO-FILLER          PIC X(25).
