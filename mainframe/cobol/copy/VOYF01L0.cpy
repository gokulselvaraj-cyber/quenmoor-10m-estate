      * ==================================================================
      * COPYBOOK : VOYF01L0 - APAC FLEET VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYF01L0.
           05  VOYF-REC-TYPE        PIC X(2).
           05  VOYF-VOYAGE-NO             PIC X(12).
           05  VOYF-FLEET-REF             PIC X(12).
           05  VOYF-VESSEL-NAME           PIC X(40).
           05  VOYF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  VOYF-PORT-OF-DISCHARGE     PIC X(5).
           05  VOYF-PERIL-CODE            PIC X(4).
           05  VOYF-STATUS-CODE           PIC X(3).
           05  VOYF-APPROVED-FLAG         PIC X.
           05  VOYF-SURVEYOR-REF          PIC X(12).
           05  VOYF-BROKER-REF            PIC X(14).
           05  VOYF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VOYF-CREATED-BY            PIC X(12).
           05  VOYF-FILLER          PIC X(28).
