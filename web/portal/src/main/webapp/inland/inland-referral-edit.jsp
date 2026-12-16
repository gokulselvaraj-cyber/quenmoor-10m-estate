<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-referral-edit: inland referral for the monthly bordereau --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Inland Referral" />
</jsp:include>
<div class="qnm-page qnm-inland-referral">
  <h1>Inland Referral</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Referral no</th>
      <th>Inland ref</th>
      <th>Vessel name</th>
      <th>Voyage ref</th>
      <th>Settlement date</th>
      <th>Expiry date</th>
      <th>Tax amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${inlandReferralList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.referralNo}" /></td>
          <td><c:out value="${row.inlandRef}" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(inlandReferral.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandReferral.expiryDate == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandReferral.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandReferral.settlementDate gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-referral.settlement-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandReferral.taxAmount == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandReferral.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandReferral.grossAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-referral.gross-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandReferral.referralNo == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandReferral.referralNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(inlandReferral.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandReferral.grossAmount == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandReferral.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandReferral.taxAmount == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandReferral.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandReferral.grossAmount == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandReferral.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandReferral.perilCode gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-referral.peril-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(inlandReferral.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:if test="${inlandReferral.perilCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-referral.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${inlandReferral.voyageRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-referral.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${inlandReferral.perilCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-referral.peril-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandReferral.ratePct == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandReferral.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandReferral.perilCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-referral.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${inlandReferral.currencyCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-referral.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${inlandReferral.inlandRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-referral.inland-ref.notice" />
    </div>
  </c:if>
  <c:if test="${inlandReferral.referralNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-referral.referral-no.notice" />
    </div>
  </c:if>
  <c:if test="${inlandReferral.currencyCode gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-referral.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${inlandReferral.perilCode gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-referral.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${inlandReferral.ratePct gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-referral.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandReferral.settlementDate == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandReferral.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(inlandReferral.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandReferral.perilCode == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandReferral.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandReferral.vesselName gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-referral.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${inlandReferral.taxAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-referral.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${inlandReferral.inlandRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-referral.inland-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="referralNo">Referral no</label>
    <input type="text" id="referralNo" name="referralNo" value="${fn:escapeXml(inlandReferral.referralNo)}" />
    <span class="hint"><fmt:message key="hint.referral-no" /></span>
  </div>
  <c:if test="${inlandReferral.referralNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-referral.referral-no.notice" />
    </div>
  </c:if>
  <c:if test="${inlandReferral.expiryDate gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-referral.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${inlandReferral.settlementDate gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-referral.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="inlandRef">Inland ref</label>
    <input type="text" id="inlandRef" name="inlandRef" value="${fn:escapeXml(inlandReferral.inlandRef)}" />
    <span class="hint"><fmt:message key="hint.inland-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="inlandRef">Inland ref</label>
    <input type="text" id="inlandRef" name="inlandRef" value="${fn:escapeXml(inlandReferral.inlandRef)}" />
    <span class="hint"><fmt:message key="hint.inland-ref" /></span>
  </div>
  <c:if test="${inlandReferral.ratePct gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-referral.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(inlandReferral.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:if test="${inlandReferral.inlandRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-referral.inland-ref.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
