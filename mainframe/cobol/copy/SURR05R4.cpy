      * ==================================================================
      * COPYBOOK : SURR05R4 - APAC1REINSURANCE SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURR05R4.
           05  SURR-REC-TYPE        PIC X(2).
           05  SURR-SURVEYOR-NO           PIC X(12).
           05  SURR-REINSURANCE-REF       PIC X(12).
           05  SURR-TREATY-REF            PIC X(12).
           05  SURR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SURR-SURVEYOR-REF          PIC X(12).
           05  SURR-CARGO-CLASS           PIC X(4).
           05  SURR-VOYAGE-REF            PIC X(16).
           05  SURR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SURR-LIEN-FLAG             PIC X.
           05  SURR-CREATED-BY            PIC X(12).
           05  SURR-VESSEL-NAME           PIC X(40).
           05  SURR-PORT-OF-LOADING       PIC X(5).
           05  SURR-INSURED-NAME          PIC X(60).
           05  SURR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SURR-FILLER          PIC X(32).
