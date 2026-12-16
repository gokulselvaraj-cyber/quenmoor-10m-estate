      * ==================================================================
      * COPYBOOK : VOYR00XO - EMEA REINSURANCE VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYR00XO.
           05  VOYR-REC-TYPE        PIC X(2).
           05  VOYR-VOYAGE-NO             PIC X(12).
           05  VOYR-REINSURANCE-REF       PIC X(12).
           05  VOYR-PERIL-CODE            PIC X(4).
           05  VOYR-STATUS-CODE           PIC X(3).
           05  VOYR-VESSEL-NAME           PIC X(40).
           05  VOYR-CREATED-TS            PIC X(26).
           05  VOYR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  VOYR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VOYR-REMARKS               PIC X(120).
           05  VOYR-FILLER          PIC X(28).
