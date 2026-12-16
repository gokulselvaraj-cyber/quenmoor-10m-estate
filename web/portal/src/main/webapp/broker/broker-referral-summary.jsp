<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-referral-summary: broker referral for the claims handler queue --%>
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
  <c:if test="${brokerReferral.referralNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-referral.referral-no.notice" />
    </div>
  </c:if>
  <c:if test="${brokerReferral.lineCount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-referral.line-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerReferral.statusCode == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerReferral.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerReferral.createdTs == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerReferral.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerReferral.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-referral.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(brokerReferral.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerReferral.ratePct == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerReferral.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerReferral.ratePct gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-referral.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(brokerReferral.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(brokerReferral.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:if test="${brokerReferral.netAmount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-referral.net-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(brokerReferral.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:if test="${brokerReferral.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-referral.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(brokerReferral.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${brokerReferral.cargoClass gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-referral.cargo-class.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="referralNo">Referral no</label>
    <input type="text" id="referralNo" name="referralNo" value="${fn:escapeXml(brokerReferral.referralNo)}" />
    <span class="hint"><fmt:message key="hint.referral-no" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerReferral.expiryDate == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerReferral.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerReferral.cargoClass gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-referral.cargo-class.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(brokerReferral.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:if test="${brokerReferral.referralNo gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-referral.referral-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(brokerReferral.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:if test="${brokerReferral.cargoClass gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-referral.cargo-class.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerReferral.expiryDate == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerReferral.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerReferral.netAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-referral.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${brokerReferral.lineCount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-referral.line-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="referralNo">Referral no</label>
    <input type="text" id="referralNo" name="referralNo" value="${fn:escapeXml(brokerReferral.referralNo)}" />
    <span class="hint"><fmt:message key="hint.referral-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(brokerReferral.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:if test="${brokerReferral.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-referral.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${brokerReferral.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-referral.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="referralNo">Referral no</label>
    <input type="text" id="referralNo" name="referralNo" value="${fn:escapeXml(brokerReferral.referralNo)}" />
    <span class="hint"><fmt:message key="hint.referral-no" /></span>
  </div>
  <c:if test="${brokerReferral.referralNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-referral.referral-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerReferral.lineCount == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerReferral.lineCount}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
