<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-offshore-invoice-list: emea offshore invoice after the broker amends the slip --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Offshore Invoice" />
</jsp:include>
<div class="qnm-page qnm-emea-offshore-invoice">
  <h1>Emea Offshore Invoice</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Invoice no</th>
      <th>Offshore ref</th>
      <th>Settlement date</th>
      <th>Voyage ref</th>
      <th>Effective date</th>
      <th>Expiry date</th>
      <th>Vessel name</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaOffshoreInvoiceList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.invoiceNo}" /></td>
          <td><c:out value="${row.offshoreRef}" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.vesselName}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${emeaOffshoreInvoice.lienFlag gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-offshore-invoice.lien-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(emeaOffshoreInvoice.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaOffshoreInvoice.lineCount == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaOffshoreInvoice.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaOffshoreInvoice.expiryDate gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-offshore-invoice.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${emeaOffshoreInvoice.expiryDate gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-offshore-invoice.expiry-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(emeaOffshoreInvoice.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(emeaOffshoreInvoice.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:if test="${emeaOffshoreInvoice.vesselName gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-offshore-invoice.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${emeaOffshoreInvoice.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-offshore-invoice.voyage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(emeaOffshoreInvoice.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(emeaOffshoreInvoice.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
