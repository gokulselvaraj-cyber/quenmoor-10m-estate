      * ==================================================================
      * COPYBOOK : INSI06OF - NORDIC1INLAND INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSI06OF.
           05  INSI-REC-TYPE        PIC X(2).
           05  INSI-INSURED-NO            PIC X(12).
           05  INSI-INLAND-REF            PIC X(10).
           05  INSI-QUANTITY              PIC S9(9) COMP.
           05  INSI-LIEN-FLAG             PIC X.
           05  INSI-PORT-OF-DISCHARGE     PIC X(5).
           05  INSI-VOYAGE-REF            PIC X(16).
           05  INSI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSI-LINE-COUNT            PIC S9(9) COMP.
           05  INSI-CREATED-BY            PIC X(12).
           05  INSI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSI-FILLER          PIC X(31).
