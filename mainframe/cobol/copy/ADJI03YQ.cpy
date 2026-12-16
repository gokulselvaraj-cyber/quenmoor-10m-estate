      * ==================================================================
      * COPYBOOK : ADJI03YQ - BALTIC INLAND ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJI03YQ.
           05  ADJI-REC-TYPE        PIC X(2).
           05  ADJI-ADJUSTER-NO           PIC X(12).
           05  ADJI-INLAND-REF            PIC X(16).
           05  ADJI-SURVEYOR-REF          PIC X(12).
           05  ADJI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ADJI-PORT-OF-LOADING       PIC X(5).
           05  ADJI-PORT-OF-DISCHARGE     PIC X(5).
           05  ADJI-LIEN-FLAG             PIC X.
           05  ADJI-STATUS-CODE           PIC X(3).
           05  ADJI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ADJI-COUNTRY-CODE          PIC X(2).
           05  ADJI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ADJI-LINE-COUNT            PIC S9(9) COMP.
           05  ADJI-APPROVED-FLAG         PIC X.
           05  ADJI-INSURED-NAME          PIC X(60).
           05  ADJI-FILLER          PIC X(18).
