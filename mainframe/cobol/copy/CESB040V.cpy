      * ==================================================================
      * COPYBOOK : CESB040V - BALTIC BROKER CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESB040V.
           05  CESB-REC-TYPE        PIC X(2).
           05  CESB-CESSION-NO            PIC X(12).
           05  CESB-BROKER-REF            PIC X(10).
           05  CESB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CESB-STATUS-CODE           PIC X(3).
           05  CESB-INSURED-NAME          PIC X(60).
           05  CESB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CESB-CANCELLED-FLAG        PIC X.
           05  CESB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CESB-QUANTITY              PIC S9(9) COMP.
           05  CESB-FILLER          PIC X(23).
