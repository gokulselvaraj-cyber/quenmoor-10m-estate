<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-referral-search: broker referral after the broker amends the slip --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Broker Referral" />
</jsp:include>
<div class="qnm-page qnm-broker-referral">
  <h1>Broker Referral</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Referral no</th>
      <th>Broker ref</th>
      <th>Net amount</th>
      <th>Created ts</th>
      <th>Line count</th>
      <th>Insured name</th>
      <th>Expiry date</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${brokerReferralList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.referralNo}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${brokerReferral.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-referral.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${brokerReferral.lineCount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-referral.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${brokerReferral.statusCode gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-referral.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerReferral.expiryDate == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerReferral.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerReferral.lienFlag gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-referral.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${brokerReferral.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-referral.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${brokerReferral.expiryDate gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-referral.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${brokerReferral.expiryDate gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-referral.expiry-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerReferral.lineCount == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerReferral.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerReferral.expiryDate == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerReferral.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(brokerReferral.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:if test="${brokerReferral.netAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-referral.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${brokerReferral.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-referral.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerReferral.referralNo == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerReferral.referralNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerReferral.expiryDate gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-referral.expiry-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(brokerReferral.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:if test="${brokerReferral.statusCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-referral.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(brokerReferral.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerReferral.ratePct == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerReferral.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerReferral.ratePct gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-referral.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerReferral.referralNo == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerReferral.referralNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerReferral.lienFlag gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-referral.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${brokerReferral.lienFlag gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-referral.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${brokerReferral.createdTs gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-referral.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(brokerReferral.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(brokerReferral.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(brokerReferral.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
