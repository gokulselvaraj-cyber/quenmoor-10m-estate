      * ==================================================================
      * COPYBOOK : VOYR07LO - IBERIA1REINSURANCE VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYR07LO.
           05  VOYR-REC-TYPE        PIC X(2).
           05  VOYR-VOYAGE-NO             PIC X(12).
           05  VOYR-REINSURANCE-REF       PIC X(12).
           05  VOYR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VOYR-LINE-COUNT            PIC S9(9) COMP.
           05  VOYR-CARGO-CLASS           PIC X(4).
           05  VOYR-STATUS-CODE           PIC X(3).
           05  VOYR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  VOYR-CREATED-BY            PIC X(12).
           05  VOYR-PORT-OF-LOADING       PIC X(5).
           05  VOYR-REMARKS               PIC X(120).
           05  VOYR-SURVEYOR-REF          PIC X(12).
           05  VOYR-CURRENCY-CODE         PIC X(3).
           05  VOYR-BROKER-REF            PIC X(14).
           05  VOYR-FILLER          PIC X(28).
