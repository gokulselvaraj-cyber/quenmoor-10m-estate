      * ==================================================================
      * COPYBOOK : SALP03PX - GULF PROJECT SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALP03PX.
           05  SALP-REC-TYPE        PIC X(2).
           05  SALP-SALVAGE-NO            PIC X(12).
           05  SALP-PROJECT-REF           PIC X(12).
           05  SALP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SALP-REMARKS               PIC X(120).
           05  SALP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SALP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SALP-CARGO-CLASS           PIC X(4).
           05  SALP-VOYAGE-REF            PIC X(16).
           05  SALP-BROKER-REF            PIC X(14).
           05  SALP-CREATED-TS            PIC X(26).
           05  SALP-PORT-OF-DISCHARGE     PIC X(5).
           05  SALP-COUNTRY-CODE          PIC X(2).
           05  SALP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SALP-CONTACT-EMAIL         PIC X(80).
           05  SALP-FILLER          PIC X(37).
