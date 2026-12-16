      * ==================================================================
      * COPYBOOK : EXPP06IL - AMER1PROJECT EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPP06IL.
           05  EXPP-REC-TYPE        PIC X(2).
           05  EXPP-EXPOSURE-NO           PIC X(12).
           05  EXPP-PROJECT-REF           PIC X(10).
           05  EXPP-APPROVED-FLAG         PIC X.
           05  EXPP-LIEN-FLAG             PIC X.
           05  EXPP-COUNTRY-CODE          PIC X(2).
           05  EXPP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXPP-LINE-COUNT            PIC S9(9) COMP.
           05  EXPP-UPDATED-TS            PIC X(26).
           05  EXPP-TREATY-REF            PIC X(12).
           05  EXPP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXPP-VESSEL-NAME           PIC X(40).
           05  EXPP-VOYAGE-REF            PIC X(16).
           05  EXPP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXPP-CREATED-BY            PIC X(12).
           05  EXPP-FILLER          PIC X(37).
