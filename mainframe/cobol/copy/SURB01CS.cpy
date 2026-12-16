      * ==================================================================
      * COPYBOOK : SURB01CS - APAC BROKER SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURB01CS.
           05  SURB-REC-TYPE        PIC X(2).
           05  SURB-SURVEYOR-NO           PIC X(12).
           05  SURB-BROKER-REF            PIC X(10).
           05  SURB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SURB-EXPIRY-DATE           PIC 9(8).
           05  SURB-EXPIRY-DATE-R REDEFINES SURB-EXPIRY-DATE.
               10  SURB-YYYY  PIC 9(4).
               10  SURB-MM    PIC 99.
               10  SURB-DD    PIC 99.
           05  SURB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SURB-CREATED-BY            PIC X(12).
           05  SURB-CREATED-TS            PIC X(26).
           05  SURB-LIEN-FLAG             PIC X.
           05  SURB-LINE-COUNT            PIC S9(9) COMP.
           05  SURB-FILLER          PIC X(20).
