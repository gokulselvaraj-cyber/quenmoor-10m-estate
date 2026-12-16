<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-broker-endorsement-list: emea broker endorsement when the vessel changes flag --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Broker Endorsement" />
</jsp:include>
<div class="qnm-page qnm-emea-broker-endorsement">
  <h1>Emea Broker Endorsement</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Endorsement no</th>
      <th>Broker ref</th>
      <th>Gross amount</th>
      <th>Container count</th>
      <th>Settlement date</th>
      <th>Currency code</th>
      <th>Country code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaBrokerEndorsementList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.endorsementNo}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${emeaBrokerEndorsement.grossAmount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-broker-endorsement.gross-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaBrokerEndorsement.effectiveDate == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaBrokerEndorsement.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(emeaBrokerEndorsement.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:if test="${emeaBrokerEndorsement.effectiveDate gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-broker-endorsement.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(emeaBrokerEndorsement.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${emeaBrokerEndorsement.grossAmount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-broker-endorsement.gross-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(emeaBrokerEndorsement.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:if test="${emeaBrokerEndorsement.endorsementNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-broker-endorsement.endorsement-no.notice" />
    </div>
  </c:if>
  <c:if test="${emeaBrokerEndorsement.containerCount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-broker-endorsement.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${emeaBrokerEndorsement.currencyCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-broker-endorsement.currency-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaBrokerEndorsement.grossAmount == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaBrokerEndorsement.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaBrokerEndorsement.currencyCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-broker-endorsement.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${emeaBrokerEndorsement.insuredName gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-broker-endorsement.insured-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaBrokerEndorsement.containerCount == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaBrokerEndorsement.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaBrokerEndorsement.brokerRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-broker-endorsement.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaBrokerEndorsement.countryCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-broker-endorsement.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${emeaBrokerEndorsement.taxAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-broker-endorsement.tax-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="endorsementNo">Endorsement no</label>
    <input type="text" id="endorsementNo" name="endorsementNo" value="${fn:escapeXml(emeaBrokerEndorsement.endorsementNo)}" />
    <span class="hint"><fmt:message key="hint.endorsement-no" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaBrokerEndorsement.taxAmount == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaBrokerEndorsement.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaBrokerEndorsement.grossAmount == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaBrokerEndorsement.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaBrokerEndorsement.grossAmount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-broker-endorsement.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaBrokerEndorsement.effectiveDate gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-broker-endorsement.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(emeaBrokerEndorsement.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${emeaBrokerEndorsement.currencyCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-broker-endorsement.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${emeaBrokerEndorsement.countryCode gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-broker-endorsement.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${emeaBrokerEndorsement.grossAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-broker-endorsement.gross-amount.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
