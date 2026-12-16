      * ==================================================================
      * COPYBOOK : SALI01YL - AMER INLAND SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALI01YL.
           05  SALI-REC-TYPE        PIC X(2).
           05  SALI-SALVAGE-NO            PIC X(12).
           05  SALI-INLAND-REF            PIC X(12).
           05  SALI-TREATY-REF            PIC X(12).
           05  SALI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SALI-CANCELLED-FLAG        PIC X.
           05  SALI-LIEN-FLAG             PIC X.
           05  SALI-VOYAGE-REF            PIC X(16).
           05  SALI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SALI-SURVEYOR-REF          PIC X(12).
           05  SALI-CREATED-BY            PIC X(12).
           05  SALI-CONTACT-EMAIL         PIC X(80).
           05  SALI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SALI-REMARKS               PIC X(120).
           05  SALI-PORT-OF-LOADING       PIC X(5).
           05  SALI-FILLER          PIC X(37).
