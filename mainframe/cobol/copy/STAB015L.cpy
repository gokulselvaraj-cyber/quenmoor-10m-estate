      * ==================================================================
      * COPYBOOK : STAB015L - APAC BROKER STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAB015L.
           05  STAB-REC-TYPE        PIC X(2).
           05  STAB-STATEMENT-NO          PIC X(12).
           05  STAB-BROKER-REF            PIC X(16).
           05  STAB-VOYAGE-REF            PIC X(16).
           05  STAB-COUNTRY-CODE          PIC X(2).
           05  STAB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  STAB-APPROVED-FLAG         PIC X.
           05  STAB-LIEN-FLAG             PIC X.
           05  STAB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  STAB-CONTACT-EMAIL         PIC X(80).
           05  STAB-CANCELLED-FLAG        PIC X.
           05  STAB-UPDATED-TS            PIC X(26).
           05  STAB-PORT-OF-DISCHARGE     PIC X(5).
           05  STAB-FILLER          PIC X(25).
