      * ==================================================================
      * COPYBOOK : VESS02XD - IBERIA STORAGE VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESS02XD.
           05  VESS-REC-TYPE        PIC X(2).
           05  VESS-VESSEL-NO             PIC X(12).
           05  VESS-STORAGE-REF           PIC X(10).
           05  VESS-VESSEL-NAME           PIC X(40).
           05  VESS-CREATED-TS            PIC X(26).
           05  VESS-LINE-COUNT            PIC S9(9) COMP.
           05  VESS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  VESS-VOYAGE-REF            PIC X(16).
           05  VESS-CANCELLED-FLAG        PIC X.
           05  VESS-CONTACT-EMAIL         PIC X(80).
           05  VESS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  VESS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  VESS-CREATED-BY            PIC X(12).
           05  VESS-APPROVED-FLAG         PIC X.
           05  VESS-FILLER          PIC X(17).
