      * ==================================================================
      * COPYBOOK : RECI00SB - EMEA INLAND RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECI00SB.
           05  RECI-REC-TYPE        PIC X(2).
           05  RECI-RECONCILIATION-NO     PIC X(12).
           05  RECI-INLAND-REF            PIC X(12).
           05  RECI-COUNTRY-CODE          PIC X(2).
           05  RECI-PORT-OF-DISCHARGE     PIC X(5).
           05  RECI-SURVEYOR-REF          PIC X(12).
           05  RECI-CREATED-BY            PIC X(12).
           05  RECI-LIEN-FLAG             PIC X.
           05  RECI-REMARKS               PIC X(120).
           05  RECI-BROKER-REF            PIC X(14).
           05  RECI-PORT-OF-LOADING       PIC X(5).
           05  RECI-INSURED-NAME          PIC X(60).
           05  RECI-CURRENCY-CODE         PIC X(3).
           05  RECI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RECI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RECI-FILLER          PIC X(27).
