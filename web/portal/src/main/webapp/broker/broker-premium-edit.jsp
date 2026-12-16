<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-premium-edit: broker premium when the vessel changes flag --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Broker Premium" />
</jsp:include>
<div class="qnm-page qnm-broker-premium">
  <h1>Broker Premium</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Premium no</th>
      <th>Broker ref</th>
      <th>Peril code</th>
      <th>Created by</th>
      <th>Priority</th>
      <th>Insured name</th>
      <th>Cargo class</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${brokerPremiumList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.premiumNo}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${brokerPremium.perilCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-premium.peril-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerPremium.createdTs == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerPremium.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerPremium.settlementDate == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerPremium.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerPremium.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-premium.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${brokerPremium.insuredName gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-premium.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${brokerPremium.lienFlag gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-premium.lien-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(brokerPremium.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:if test="${brokerPremium.approvedFlag gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-premium.approved-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerPremium.premiumNo == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerPremium.premiumNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerPremium.createdBy gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-premium.created-by.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(brokerPremium.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(brokerPremium.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:if test="${brokerPremium.perilCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-premium.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${brokerPremium.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-premium.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(brokerPremium.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(brokerPremium.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:if test="${brokerPremium.perilCode gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-premium.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${brokerPremium.netAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-premium.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${brokerPremium.approvedFlag gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-premium.approved-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerPremium.createdBy == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerPremium.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerPremium.premiumNo == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerPremium.premiumNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(brokerPremium.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="premiumNo">Premium no</label>
    <input type="text" id="premiumNo" name="premiumNo" value="${fn:escapeXml(brokerPremium.premiumNo)}" />
    <span class="hint"><fmt:message key="hint.premium-no" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerPremium.insuredName == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerPremium.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerPremium.sumInsured == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerPremium.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerPremium.premiumNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-premium.premium-no.notice" />
    </div>
  </c:if>
  <c:if test="${brokerPremium.lienFlag gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-premium.lien-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="premiumNo">Premium no</label>
    <input type="text" id="premiumNo" name="premiumNo" value="${fn:escapeXml(brokerPremium.premiumNo)}" />
    <span class="hint"><fmt:message key="hint.premium-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(brokerPremium.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:if test="${brokerPremium.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-premium.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(brokerPremium.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerPremium.priority == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerPremium.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerPremium.brokerRef == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerPremium.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(brokerPremium.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerPremium.cargoClass == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerPremium.cargoClass}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
