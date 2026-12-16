      * ==================================================================
      * COPYBOOK : VOYM02VO - IBERIA MARINE VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYM02VO.
           05  VOYM-REC-TYPE        PIC X(2).
           05  VOYM-VOYAGE-NO             PIC X(12).
           05  VOYM-MARINE-REF            PIC X(12).
           05  VOYM-COUNTRY-CODE          PIC X(2).
           05  VOYM-PORT-OF-LOADING       PIC X(5).
           05  VOYM-PRIORITY              PIC S9(9) COMP.
           05  VOYM-CONTACT-EMAIL         PIC X(80).
           05  VOYM-CREATED-TS            PIC X(26).
           05  VOYM-STATUS-CODE           PIC X(3).
           05  VOYM-SETTLEMENT-DATE       PIC 9(8).
           05  VOYM-SETTLEMENT-DATE-R REDEFINES VOYM-SETTLEMENT-DATE.
               10  VOYM-YYYY  PIC 9(4).
               10  VOYM-MM    PIC 99.
               10  VOYM-DD    PIC 99.
           05  VOYM-LIEN-FLAG             PIC X.
           05  VOYM-FILLER          PIC X(28).
