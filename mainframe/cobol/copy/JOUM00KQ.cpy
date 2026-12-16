      * ==================================================================
      * COPYBOOK : JOUM00KQ - EMEA MARINE JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUM00KQ.
           05  JOUM-REC-TYPE        PIC X(2).
           05  JOUM-JOURNAL-NO            PIC X(12).
           05  JOUM-MARINE-REF            PIC X(16).
           05  JOUM-CANCELLED-FLAG        PIC X.
           05  JOUM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  JOUM-CONTACT-EMAIL         PIC X(80).
           05  JOUM-LINE-COUNT            PIC S9(9) COMP.
           05  JOUM-VESSEL-NAME           PIC X(40).
           05  JOUM-PERIL-CODE            PIC X(4).
           05  JOUM-BROKER-REF            PIC X(14).
           05  JOUM-LIEN-FLAG             PIC X.
           05  JOUM-APPROVED-FLAG         PIC X.
           05  JOUM-VOYAGE-REF            PIC X(16).
           05  JOUM-SURVEYOR-REF          PIC X(12).
           05  JOUM-FILLER          PIC X(18).
