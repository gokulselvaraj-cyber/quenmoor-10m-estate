      * ==================================================================
      * COPYBOOK : ENDI024T - AMER INLAND ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDI024T.
           05  ENDI-REC-TYPE        PIC X(2).
           05  ENDI-ENDORSEMENT-NO        PIC X(12).
           05  ENDI-INLAND-REF            PIC X(12).
           05  ENDI-TREATY-REF            PIC X(12).
           05  ENDI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ENDI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDI-COUNTRY-CODE          PIC X(2).
           05  ENDI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ENDI-PORT-OF-LOADING       PIC X(5).
           05  ENDI-SURVEYOR-REF          PIC X(12).
           05  ENDI-LIEN-FLAG             PIC X.
           05  ENDI-FILLER          PIC X(21).
