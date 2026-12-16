<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- offshore-exclusion-edit: offshore exclusion for the monthly bordereau --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Offshore Exclusion" />
</jsp:include>
<div class="qnm-page qnm-offshore-exclusion">
  <h1>Offshore Exclusion</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Exclusion no</th>
      <th>Offshore ref</th>
      <th>Created by</th>
      <th>Contact email</th>
      <th>Deductible amount</th>
      <th>Peril code</th>
      <th>Insured name</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${offshoreExclusionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.exclusionNo}" /></td>
          <td><c:out value="${row.offshoreRef}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${offshoreExclusion.createdBy == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreExclusion.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreExclusion.expiryDate gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-exclusion.expiry-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(offshoreExclusion.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="offshoreRef">Offshore ref</label>
    <input type="text" id="offshoreRef" name="offshoreRef" value="${fn:escapeXml(offshoreExclusion.offshoreRef)}" />
    <span class="hint"><fmt:message key="hint.offshore-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreExclusion.contactEmail == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreExclusion.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(offshoreExclusion.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(offshoreExclusion.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:if test="${offshoreExclusion.expiryDate gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-exclusion.expiry-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(offshoreExclusion.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreExclusion.insuredName == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreExclusion.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(offshoreExclusion.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${offshoreExclusion.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-exclusion.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreExclusion.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-exclusion.insured-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreExclusion.offshoreRef == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreExclusion.offshoreRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreExclusion.deductibleAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-exclusion.deductible-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(offshoreExclusion.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${offshoreExclusion.containerCount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-exclusion.container-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreExclusion.createdBy == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreExclusion.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreExclusion.insuredName gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-exclusion.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(offshoreExclusion.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreExclusion.contactEmail == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreExclusion.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreExclusion.exclusionNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-exclusion.exclusion-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="exclusionNo">Exclusion no</label>
    <input type="text" id="exclusionNo" name="exclusionNo" value="${fn:escapeXml(offshoreExclusion.exclusionNo)}" />
    <span class="hint"><fmt:message key="hint.exclusion-no" /></span>
  </div>
  <c:if test="${offshoreExclusion.perilCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-exclusion.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreExclusion.contactEmail gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-exclusion.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(offshoreExclusion.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${offshoreExclusion.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-exclusion.created-by.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(offshoreExclusion.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:if test="${offshoreExclusion.containerCount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-exclusion.container-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="exclusionNo">Exclusion no</label>
    <input type="text" id="exclusionNo" name="exclusionNo" value="${fn:escapeXml(offshoreExclusion.exclusionNo)}" />
    <span class="hint"><fmt:message key="hint.exclusion-no" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreExclusion.deductibleAmount == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreExclusion.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
