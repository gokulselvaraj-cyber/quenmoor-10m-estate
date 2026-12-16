      * ==================================================================
      * COPYBOOK : PREB01B5 - APAC BROKER PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREB01B5.
           05  PREB-REC-TYPE        PIC X(2).
           05  PREB-PREMIUM-NO            PIC X(12).
           05  PREB-BROKER-REF            PIC X(12).
           05  PREB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PREB-QUANTITY              PIC S9(9) COMP.
           05  PREB-CREATED-BY            PIC X(12).
           05  PREB-LINE-COUNT            PIC S9(9) COMP.
           05  PREB-CREATED-TS            PIC X(26).
           05  PREB-LIEN-FLAG             PIC X.
           05  PREB-CANCELLED-FLAG        PIC X.
           05  PREB-COUNTRY-CODE          PIC X(2).
           05  PREB-PRIORITY              PIC S9(9) COMP.
           05  PREB-SURVEYOR-REF          PIC X(12).
           05  PREB-VOYAGE-REF            PIC X(16).
           05  PREB-FILLER          PIC X(33).
