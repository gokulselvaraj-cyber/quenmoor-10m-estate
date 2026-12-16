<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-referral-edit: hull referral so finance can reconcile --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Hull Referral" />
</jsp:include>
<div class="qnm-page qnm-hull-referral">
  <h1>Hull Referral</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Referral no</th>
      <th>Hull ref</th>
      <th>Status code</th>
      <th>Broker ref</th>
      <th>Sum insured</th>
      <th>Cargo class</th>
      <th>Gross amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${hullReferralList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.referralNo}" /></td>
          <td><c:out value="${row.hullRef}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${hullReferral.grossAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-referral.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${hullReferral.reserveAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-referral.reserve-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullReferral.hullRef == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullReferral.hullRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullReferral.cargoClass gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-referral.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${hullReferral.grossAmount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-referral.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${hullReferral.referralNo gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-referral.referral-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(hullReferral.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:if test="${hullReferral.statusCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-referral.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullReferral.referralNo == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullReferral.referralNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(hullReferral.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:if test="${hullReferral.cargoClass gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-referral.cargo-class.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(hullReferral.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(hullReferral.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:if test="${hullReferral.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-referral.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(hullReferral.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${hullReferral.reserveAmount == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullReferral.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullReferral.grossAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-referral.gross-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="referralNo">Referral no</label>
    <input type="text" id="referralNo" name="referralNo" value="${fn:escapeXml(hullReferral.referralNo)}" />
    <span class="hint"><fmt:message key="hint.referral-no" /></span>
  </div>
  <c:if test="${hullReferral.grossAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-referral.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${hullReferral.cargoClass gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-referral.cargo-class.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(hullReferral.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="referralNo">Referral no</label>
    <input type="text" id="referralNo" name="referralNo" value="${fn:escapeXml(hullReferral.referralNo)}" />
    <span class="hint"><fmt:message key="hint.referral-no" /></span>
  </div>
  <c:choose>
    <c:when test="${hullReferral.hullRef == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullReferral.hullRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullReferral.grossAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-referral.gross-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(hullReferral.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(hullReferral.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(hullReferral.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${hullReferral.brokerRef == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullReferral.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(hullReferral.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(hullReferral.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:if test="${hullReferral.expiryDate gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-referral.expiry-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(hullReferral.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:if test="${hullReferral.referralNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-referral.referral-no.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
