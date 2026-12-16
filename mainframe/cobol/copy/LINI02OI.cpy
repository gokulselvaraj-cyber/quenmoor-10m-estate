      * ==================================================================
      * COPYBOOK : LINI02OI - NORDIC INLAND LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINI02OI.
           05  LINI-REC-TYPE        PIC X(2).
           05  LINI-LINESLIP-NO           PIC X(12).
           05  LINI-INLAND-REF            PIC X(10).
           05  LINI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LINI-SURVEYOR-REF          PIC X(12).
           05  LINI-VOYAGE-REF            PIC X(16).
           05  LINI-STATUS-CODE           PIC X(3).
           05  LINI-TREATY-REF            PIC X(12).
           05  LINI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LINI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LINI-LIEN-FLAG             PIC X.
           05  LINI-BROKER-REF            PIC X(14).
           05  LINI-QUANTITY              PIC S9(9) COMP.
           05  LINI-FILLER          PIC X(34).
