      * ==================================================================
      * COPYBOOK : INSP03YS - BALTIC PROJECT INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSP03YS.
           05  INSP-REC-TYPE        PIC X(2).
           05  INSP-INSTALMENT-NO         PIC X(12).
           05  INSP-PROJECT-REF           PIC X(10).
           05  INSP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSP-LINE-COUNT            PIC S9(9) COMP.
           05  INSP-VESSEL-NAME           PIC X(40).
           05  INSP-INSURED-NAME          PIC X(60).
           05  INSP-SURVEYOR-REF          PIC X(12).
           05  INSP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSP-VOYAGE-REF            PIC X(16).
           05  INSP-COUNTRY-CODE          PIC X(2).
           05  INSP-CREATED-BY            PIC X(12).
           05  INSP-PRIORITY              PIC S9(9) COMP.
           05  INSP-PORT-OF-LOADING       PIC X(5).
           05  INSP-LIEN-FLAG             PIC X.
           05  INSP-FILLER          PIC X(20).
