      * ==================================================================
      * COPYBOOK : BORL0739 - NORDIC1LIABILITY BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORL0739.
           05  BORL-REC-TYPE        PIC X(2).
           05  BORL-BORDEREAU-NO          PIC X(12).
           05  BORL-LIABILITY-REF         PIC X(16).
           05  BORL-INSURED-NAME          PIC X(60).
           05  BORL-CREATED-BY            PIC X(12).
           05  BORL-LINE-COUNT            PIC S9(9) COMP.
           05  BORL-BROKER-REF            PIC X(14).
           05  BORL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  BORL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  BORL-PERIL-CODE            PIC X(4).
           05  BORL-SURVEYOR-REF          PIC X(12).
           05  BORL-FILLER          PIC X(37).
