      * ==================================================================
      * COPYBOOK : QUOI01PQ - AMER INLAND QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOI01PQ.
           05  QUOI-REC-TYPE        PIC X(2).
           05  QUOI-QUOTE-NO              PIC X(12).
           05  QUOI-INLAND-REF            PIC X(12).
           05  QUOI-VESSEL-NAME           PIC X(40).
           05  QUOI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  QUOI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  QUOI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  QUOI-LIEN-FLAG             PIC X.
           05  QUOI-PORT-OF-DISCHARGE     PIC X(5).
           05  QUOI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  QUOI-STATUS-CODE           PIC X(3).
           05  QUOI-VOYAGE-REF            PIC X(16).
           05  QUOI-FILLER          PIC X(30).
