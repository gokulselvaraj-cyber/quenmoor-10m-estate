      * ==================================================================
      * COPYBOOK : INVB02I3 - NORDIC BROKER INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVB02I3.
           05  INVB-REC-TYPE        PIC X(2).
           05  INVB-INVOICE-NO            PIC X(12).
           05  INVB-BROKER-REF            PIC X(16).
           05  INVB-CREATED-TS            PIC X(26).
           05  INVB-PERIL-CODE            PIC X(4).
           05  INVB-REMARKS               PIC X(120).
           05  INVB-SURVEYOR-REF          PIC X(12).
           05  INVB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INVB-INSURED-NAME          PIC X(60).
           05  INVB-LINE-COUNT            PIC S9(9) COMP.
           05  INVB-VOYAGE-REF            PIC X(16).
           05  INVB-LIEN-FLAG             PIC X.
           05  INVB-STATUS-CODE           PIC X(3).
           05  INVB-CARGO-CLASS           PIC X(4).
           05  INVB-FILLER          PIC X(19).
