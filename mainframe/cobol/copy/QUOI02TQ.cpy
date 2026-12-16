      * ==================================================================
      * COPYBOOK : QUOI02TQ - IBERIA INLAND QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOI02TQ.
           05  QUOI-REC-TYPE        PIC X(2).
           05  QUOI-QUOTE-NO              PIC X(12).
           05  QUOI-INLAND-REF            PIC X(12).
           05  QUOI-STATUS-CODE           PIC X(3).
           05  QUOI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  QUOI-VOYAGE-REF            PIC X(16).
           05  QUOI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  QUOI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  QUOI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  QUOI-INSURED-NAME          PIC X(60).
           05  QUOI-CARGO-CLASS           PIC X(4).
           05  QUOI-APPROVED-FLAG         PIC X.
           05  QUOI-PRIORITY              PIC S9(9) COMP.
           05  QUOI-SURVEYOR-REF          PIC X(12).
           05  QUOI-FILLER          PIC X(30).
