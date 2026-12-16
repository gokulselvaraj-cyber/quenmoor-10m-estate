      * ==================================================================
      * COPYBOOK : BORO067L - AMER1OFFSHORE BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORO067L.
           05  BORO-REC-TYPE        PIC X(2).
           05  BORO-BORDEREAU-NO          PIC X(12).
           05  BORO-OFFSHORE-REF          PIC X(16).
           05  BORO-LINE-COUNT            PIC S9(9) COMP.
           05  BORO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  BORO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BORO-COUNTRY-CODE          PIC X(2).
           05  BORO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  BORO-INSURED-NAME          PIC X(60).
           05  BORO-SURVEYOR-REF          PIC X(12).
           05  BORO-PORT-OF-DISCHARGE     PIC X(5).
           05  BORO-FILLER          PIC X(25).
