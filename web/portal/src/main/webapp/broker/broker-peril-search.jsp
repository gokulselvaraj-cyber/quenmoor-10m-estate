<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-peril-search: broker peril after the broker amends the slip --%>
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
  <c:if test="${brokerPeril.taxAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-peril.tax-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerPeril.contactEmail == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerPeril.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerPeril.contactEmail gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-peril.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${brokerPeril.perilNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-peril.peril-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerPeril.countryCode == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerPeril.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerPeril.ratePct == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerPeril.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerPeril.contactEmail == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerPeril.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(brokerPeril.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${brokerPeril.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-peril.insured-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerPeril.countryCode == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerPeril.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerPeril.expiryDate gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-peril.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${brokerPeril.expiryDate gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-peril.expiry-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerPeril.quantity == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerPeril.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerPeril.portOfDischarge == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerPeril.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(brokerPeril.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(brokerPeril.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${brokerPeril.voyageRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-peril.voyage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerPeril.portOfDischarge == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerPeril.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerPeril.quantity == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerPeril.quantity}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(brokerPeril.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerPeril.approvedFlag == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerPeril.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerPeril.countryCode == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerPeril.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerPeril.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-peril.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerPeril.countryCode == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerPeril.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(brokerPeril.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(brokerPeril.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerPeril.deductibleAmount == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerPeril.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerPeril.insuredName == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerPeril.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerPeril.countryCode == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerPeril.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerPeril.brokerRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-peril.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${brokerPeril.portOfDischarge gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-peril.port-of-discharge.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(brokerPeril.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:if test="${brokerPeril.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-peril.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${brokerPeril.quantity gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-peril.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerPeril.countryCode == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerPeril.countryCode}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
