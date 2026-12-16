      * ==================================================================
      * COPYBOOK : POLC01O0 - AMER CARGO POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLC01O0.
           05  POLC-REC-TYPE        PIC X(2).
           05  POLC-POLICY-NO             PIC X(12).
           05  POLC-CARGO-REF             PIC X(12).
           05  POLC-LIEN-FLAG             PIC X.
           05  POLC-APPROVED-FLAG         PIC X.
           05  POLC-PORT-OF-LOADING       PIC X(5).
           05  POLC-SURVEYOR-REF          PIC X(12).
           05  POLC-TREATY-REF            PIC X(12).
           05  POLC-CREATED-BY            PIC X(12).
           05  POLC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  POLC-BROKER-REF            PIC X(14).
           05  POLC-FILLER          PIC X(16).
