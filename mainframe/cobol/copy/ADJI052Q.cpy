      * ==================================================================
      * COPYBOOK : ADJI052Q - EMEA1INLAND ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJI052Q.
           05  ADJI-REC-TYPE        PIC X(2).
           05  ADJI-ADJUSTER-NO           PIC X(12).
           05  ADJI-INLAND-REF            PIC X(12).
           05  ADJI-CREATED-BY            PIC X(12).
           05  ADJI-APPROVED-FLAG         PIC X.
           05  ADJI-PORT-OF-LOADING       PIC X(5).
           05  ADJI-TREATY-REF            PIC X(12).
           05  ADJI-BROKER-REF            PIC X(14).
           05  ADJI-STATUS-CODE           PIC X(3).
           05  ADJI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ADJI-COUNTRY-CODE          PIC X(2).
           05  ADJI-VOYAGE-REF            PIC X(16).
           05  ADJI-FILLER          PIC X(18).
