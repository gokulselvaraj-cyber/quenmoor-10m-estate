      * ==================================================================
      * COPYBOOK : CARF0188 - APAC FLEET CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARF0188.
           05  CARF-REC-TYPE        PIC X(2).
           05  CARF-CARRIER-NO            PIC X(12).
           05  CARF-FLEET-REF             PIC X(10).
           05  CARF-LIEN-FLAG             PIC X.
           05  CARF-CONTACT-EMAIL         PIC X(80).
           05  CARF-SURVEYOR-REF          PIC X(12).
           05  CARF-VOYAGE-REF            PIC X(16).
           05  CARF-CREATED-TS            PIC X(26).
           05  CARF-PERIL-CODE            PIC X(4).
           05  CARF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CARF-BROKER-REF            PIC X(14).
           05  CARF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CARF-CARGO-CLASS           PIC X(4).
           05  CARF-FILLER          PIC X(24).
