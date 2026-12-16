<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- reinsurance-premium-detail: reinsurance premium for the claims handler queue --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Reinsurance Premium" />
</jsp:include>
<div class="qnm-page qnm-reinsurance-premium">
  <h1>Reinsurance Premium</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Premium no</th>
      <th>Reinsurance ref</th>
      <th>Contact email</th>
      <th>Effective date</th>
      <th>Voyage ref</th>
      <th>Broker ref</th>
      <th>Created by</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${reinsurancePremiumList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.premiumNo}" /></td>
          <td><c:out value="${row.reinsuranceRef}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(reinsurancePremium.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:if test="${reinsurancePremium.taxAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-premium.tax-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsurancePremium.taxAmount == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsurancePremium.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="reinsuranceRef">Reinsurance ref</label>
    <input type="text" id="reinsuranceRef" name="reinsuranceRef" value="${fn:escapeXml(reinsurancePremium.reinsuranceRef)}" />
    <span class="hint"><fmt:message key="hint.reinsurance-ref" /></span>
  </div>
  <c:if test="${reinsurancePremium.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-premium.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(reinsurancePremium.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:if test="${reinsurancePremium.contactEmail gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-premium.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsurancePremium.createdTs == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsurancePremium.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsurancePremium.effectiveDate gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-premium.effective-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsurancePremium.grossWeightKg == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsurancePremium.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${reinsurancePremium.contactEmail == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsurancePremium.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(reinsurancePremium.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:choose>
    <c:when test="${reinsurancePremium.grossWeightKg == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsurancePremium.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(reinsurancePremium.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:if test="${reinsurancePremium.taxAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-premium.tax-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(reinsurancePremium.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(reinsurancePremium.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${reinsurancePremium.effectiveDate == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsurancePremium.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsurancePremium.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-premium.insured-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsurancePremium.insuredName == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsurancePremium.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsurancePremium.contactEmail gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-premium.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsurancePremium.taxAmount == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsurancePremium.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsurancePremium.insuredName gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-premium.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${reinsurancePremium.countryCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-premium.country-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsurancePremium.createdBy == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsurancePremium.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="premiumNo">Premium no</label>
    <input type="text" id="premiumNo" name="premiumNo" value="${fn:escapeXml(reinsurancePremium.premiumNo)}" />
    <span class="hint"><fmt:message key="hint.premium-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(reinsurancePremium.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(reinsurancePremium.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:if test="${reinsurancePremium.voyageRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-premium.voyage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(reinsurancePremium.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:if test="${reinsurancePremium.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-premium.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${reinsurancePremium.effectiveDate gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-premium.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(reinsurancePremium.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
