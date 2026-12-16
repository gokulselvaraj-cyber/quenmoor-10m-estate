<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- reinsurance-document-edit: reinsurance document when the vessel changes flag --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Reinsurance Document" />
</jsp:include>
<div class="qnm-page qnm-reinsurance-document">
  <h1>Reinsurance Document</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Document no</th>
      <th>Reinsurance ref</th>
      <th>Broker ref</th>
      <th>Reserve amount</th>
      <th>Treaty ref</th>
      <th>Currency code</th>
      <th>Deductible amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${reinsuranceDocumentList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.documentNo}" /></td>
          <td><c:out value="${row.reinsuranceRef}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(reinsuranceDocument.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <div class="qnm-field">
    <label for="reinsuranceRef">Reinsurance ref</label>
    <input type="text" id="reinsuranceRef" name="reinsuranceRef" value="${fn:escapeXml(reinsuranceDocument.reinsuranceRef)}" />
    <span class="hint"><fmt:message key="hint.reinsurance-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="documentNo">Document no</label>
    <input type="text" id="documentNo" name="documentNo" value="${fn:escapeXml(reinsuranceDocument.documentNo)}" />
    <span class="hint"><fmt:message key="hint.document-no" /></span>
  </div>
  <c:choose>
    <c:when test="${reinsuranceDocument.contactEmail == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceDocument.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceDocument.portOfDischarge gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-document.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceDocument.portOfDischarge gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-document.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceDocument.treatyRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-document.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceDocument.documentNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-document.document-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceDocument.portOfDischarge == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceDocument.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(reinsuranceDocument.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(reinsuranceDocument.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:if test="${reinsuranceDocument.brokerRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-document.broker-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceDocument.expiryDate == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceDocument.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(reinsuranceDocument.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:if test="${reinsuranceDocument.reinsuranceRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-document.reinsurance-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(reinsuranceDocument.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:choose>
    <c:when test="${reinsuranceDocument.statusCode == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceDocument.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceDocument.portOfDischarge gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-document.port-of-discharge.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(reinsuranceDocument.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${reinsuranceDocument.perilCode == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceDocument.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${reinsuranceDocument.contactEmail == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceDocument.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${reinsuranceDocument.perilCode == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceDocument.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceDocument.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-document.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceDocument.currencyCode gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-document.currency-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(reinsuranceDocument.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:choose>
    <c:when test="${reinsuranceDocument.reserveAmount == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceDocument.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${reinsuranceDocument.portOfDischarge == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceDocument.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceDocument.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-document.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceDocument.reinsuranceRef == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceDocument.reinsuranceRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(reinsuranceDocument.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:if test="${reinsuranceDocument.treatyRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-document.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceDocument.brokerRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-document.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceDocument.reserveAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-document.reserve-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(reinsuranceDocument.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:if test="${reinsuranceDocument.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-document.broker-ref.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
