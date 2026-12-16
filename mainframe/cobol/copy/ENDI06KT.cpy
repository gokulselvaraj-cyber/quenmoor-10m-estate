      * ==================================================================
      * COPYBOOK : ENDI06KT - AMER1INLAND ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDI06KT.
           05  ENDI-REC-TYPE        PIC X(2).
           05  ENDI-ENDORSEMENT-NO        PIC X(12).
           05  ENDI-INLAND-REF            PIC X(12).
           05  ENDI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDI-APPROVED-FLAG         PIC X.
           05  ENDI-CREATED-BY            PIC X(12).
           05  ENDI-PORT-OF-LOADING       PIC X(5).
           05  ENDI-REMARKS               PIC X(120).
           05  ENDI-PRIORITY              PIC S9(9) COMP.
           05  ENDI-PERIL-CODE            PIC X(4).
           05  ENDI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ENDI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ENDI-SURVEYOR-REF          PIC X(12).
           05  ENDI-VOYAGE-REF            PIC X(16).
           05  ENDI-FILLER          PIC X(21).
