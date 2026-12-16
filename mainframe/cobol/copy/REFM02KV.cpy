      * ==================================================================
      * COPYBOOK : REFM02KV - NORDIC MARINE REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFM02KV.
           05  REFM-REC-TYPE        PIC X(2).
           05  REFM-REFERRAL-NO           PIC X(12).
           05  REFM-MARINE-REF            PIC X(12).
           05  REFM-PORT-OF-LOADING       PIC X(5).
           05  REFM-VOYAGE-REF            PIC X(16).
           05  REFM-UPDATED-TS            PIC X(26).
           05  REFM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  REFM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  REFM-LINE-COUNT            PIC S9(9) COMP.
           05  REFM-SURVEYOR-REF          PIC X(12).
           05  REFM-COUNTRY-CODE          PIC X(2).
           05  REFM-BROKER-REF            PIC X(14).
           05  REFM-STATUS-CODE           PIC X(3).
           05  REFM-FILLER          PIC X(23).
