      * ==================================================================
      * COPYBOOK : RECB07QB - IBERIA1BROKER RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECB07QB.
           05  RECB-REC-TYPE        PIC X(2).
           05  RECB-RECONCILIATION-NO     PIC X(12).
           05  RECB-BROKER-REF            PIC X(16).
           05  RECB-PRIORITY              PIC S9(9) COMP.
           05  RECB-SURVEYOR-REF          PIC X(12).
           05  RECB-CARGO-CLASS           PIC X(4).
           05  RECB-CREATED-BY            PIC X(12).
           05  RECB-LIEN-FLAG             PIC X.
           05  RECB-QUANTITY              PIC S9(9) COMP.
           05  RECB-APPROVED-FLAG         PIC X.
           05  RECB-FILLER          PIC X(27).
