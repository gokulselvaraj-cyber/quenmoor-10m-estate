<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-broker-cession-list: emea broker cession for the quarter-end accrual --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Broker Cession" />
</jsp:include>
<div class="qnm-page qnm-emea-broker-cession">
  <h1>Emea Broker Cession</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Cession no</th>
      <th>Broker ref</th>
      <th>Sum insured</th>
      <th>Treaty ref</th>
      <th>Container count</th>
      <th>Voyage ref</th>
      <th>Lien flag</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaBrokerCessionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.cessionNo}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${emeaBrokerCession.containerCount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-broker-cession.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${emeaBrokerCession.sumInsured gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-broker-cession.sum-insured.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaBrokerCession.brokerRef == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaBrokerCession.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaBrokerCession.currencyCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-broker-cession.currency-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(emeaBrokerCession.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:if test="${emeaBrokerCession.effectiveDate gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-broker-cession.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(emeaBrokerCession.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:if test="${emeaBrokerCession.grossAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-broker-cession.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaBrokerCession.containerCount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-broker-cession.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${emeaBrokerCession.lienFlag gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-broker-cession.lien-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaBrokerCession.voyageRef == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaBrokerCession.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaBrokerCession.cessionNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-broker-cession.cession-no.notice" />
    </div>
  </c:if>
  <c:if test="${emeaBrokerCession.settlementDate gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-broker-cession.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${emeaBrokerCession.sumInsured gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-broker-cession.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${emeaBrokerCession.cessionNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-broker-cession.cession-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(emeaBrokerCession.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${emeaBrokerCession.brokerRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-broker-cession.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaBrokerCession.lienFlag gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-broker-cession.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${emeaBrokerCession.voyageRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-broker-cession.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaBrokerCession.lienFlag gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-broker-cession.lien-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaBrokerCession.currencyCode == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaBrokerCession.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaBrokerCession.brokerRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-broker-cession.broker-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaBrokerCession.lienFlag == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaBrokerCession.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(emeaBrokerCession.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${emeaBrokerCession.effectiveDate gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-broker-cession.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${emeaBrokerCession.containerCount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-broker-cession.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${emeaBrokerCession.currencyCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-broker-cession.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${emeaBrokerCession.settlementDate gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-broker-cession.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${emeaBrokerCession.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-broker-cession.voyage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(emeaBrokerCession.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaBrokerCession.grossAmount == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaBrokerCession.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(emeaBrokerCession.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:if test="${emeaBrokerCession.grossAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-broker-cession.gross-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(emeaBrokerCession.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaBrokerCession.sumInsured == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaBrokerCession.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaBrokerCession.settlementDate gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-broker-cession.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(emeaBrokerCession.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:if test="${emeaBrokerCession.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-broker-cession.voyage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaBrokerCession.settlementDate == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaBrokerCession.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaBrokerCession.settlementDate gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-broker-cession.settlement-date.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
