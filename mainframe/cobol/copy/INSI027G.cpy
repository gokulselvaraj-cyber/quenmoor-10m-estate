      * ==================================================================
      * COPYBOOK : INSI027G - AMER INLAND INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSI027G.
           05  INSI-REC-TYPE        PIC X(2).
           05  INSI-INSTALMENT-NO         PIC X(12).
           05  INSI-INLAND-REF            PIC X(10).
           05  INSI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSI-LIEN-FLAG             PIC X.
           05  INSI-CONTACT-EMAIL         PIC X(80).
           05  INSI-CANCELLED-FLAG        PIC X.
           05  INSI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSI-SURVEYOR-REF          PIC X(12).
           05  INSI-TREATY-REF            PIC X(12).
           05  INSI-STATUS-CODE           PIC X(3).
           05  INSI-CARGO-CLASS           PIC X(4).
           05  INSI-FILLER          PIC X(20).
