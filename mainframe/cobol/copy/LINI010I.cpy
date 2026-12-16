      * ==================================================================
      * COPYBOOK : LINI010I - EMEA INLAND LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINI010I.
           05  LINI-REC-TYPE        PIC X(2).
           05  LINI-LINESLIP-NO           PIC X(12).
           05  LINI-INLAND-REF            PIC X(16).
           05  LINI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LINI-CONTACT-EMAIL         PIC X(80).
           05  LINI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LINI-LIEN-FLAG             PIC X.
           05  LINI-VOYAGE-REF            PIC X(16).
           05  LINI-CREATED-TS            PIC X(26).
           05  LINI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LINI-PORT-OF-LOADING       PIC X(5).
           05  LINI-APPROVED-FLAG         PIC X.
           05  LINI-FILLER          PIC X(34).
