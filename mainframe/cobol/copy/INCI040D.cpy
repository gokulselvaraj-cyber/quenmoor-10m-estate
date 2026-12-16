      * ==================================================================
      * COPYBOOK : INCI040D - BALTIC INLAND INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCI040D.
           05  INCI-REC-TYPE        PIC X(2).
           05  INCI-INCIDENT-NO           PIC X(12).
           05  INCI-INLAND-REF            PIC X(12).
           05  INCI-APPROVED-FLAG         PIC X.
           05  INCI-PORT-OF-LOADING       PIC X(5).
           05  INCI-COUNTRY-CODE          PIC X(2).
           05  INCI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INCI-VOYAGE-REF            PIC X(16).
           05  INCI-PRIORITY              PIC S9(9) COMP.
           05  INCI-BROKER-REF            PIC X(14).
           05  INCI-FILLER          PIC X(29).
