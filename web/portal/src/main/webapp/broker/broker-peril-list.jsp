<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-peril-list: broker peril ahead of the audit cut-off --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Broker Peril" />
</jsp:include>
<div class="qnm-page qnm-broker-peril">
  <h1>Broker Peril</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Peril no</th>
      <th>Broker ref</th>
      <th>Expiry date</th>
      <th>Port of discharge</th>
      <th>Approved flag</th>
      <th>Contact email</th>
      <th>Voyage ref</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${brokerPerilList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.perilNo}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(brokerPeril.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(brokerPeril.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:if test="${brokerPeril.countryCode gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-peril.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${brokerPeril.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-peril.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${brokerPeril.perilCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-peril.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${brokerPeril.brokerRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-peril.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${brokerPeril.taxAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-peril.tax-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerPeril.expiryDate == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerPeril.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(brokerPeril.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(brokerPeril.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:if test="${brokerPeril.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-peril.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${brokerPeril.deductibleAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-peril.deductible-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(brokerPeril.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(brokerPeril.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerPeril.contactEmail == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerPeril.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerPeril.perilCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-peril.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${brokerPeril.perilCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-peril.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${brokerPeril.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-peril.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${brokerPeril.countryCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-peril.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(brokerPeril.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(brokerPeril.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(brokerPeril.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:if test="${brokerPeril.perilNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-peril.peril-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(brokerPeril.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(brokerPeril.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(brokerPeril.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:if test="${brokerPeril.perilCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-peril.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${brokerPeril.countryCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-peril.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilNo">Peril no</label>
    <input type="text" id="perilNo" name="perilNo" value="${fn:escapeXml(brokerPeril.perilNo)}" />
    <span class="hint"><fmt:message key="hint.peril-no" /></span>
  </div>
  <c:if test="${brokerPeril.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-peril.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${brokerPeril.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-peril.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerPeril.perilCode == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerPeril.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerPeril.approvedFlag gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-peril.approved-flag.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
