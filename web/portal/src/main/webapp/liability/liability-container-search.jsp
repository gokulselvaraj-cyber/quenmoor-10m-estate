<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- liability-container-search: liability container for the claims handler queue --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Liability Container" />
</jsp:include>
<div class="qnm-page qnm-liability-container">
  <h1>Liability Container</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Container no</th>
      <th>Liability ref</th>
      <th>Insured name</th>
      <th>Lien flag</th>
      <th>Remarks</th>
      <th>Peril code</th>
      <th>Settlement date</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${liabilityContainerList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.containerNo}" /></td>
          <td><c:out value="${row.liabilityRef}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(liabilityContainer.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityContainer.effectiveDate == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityContainer.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="liabilityRef">Liability ref</label>
    <input type="text" id="liabilityRef" name="liabilityRef" value="${fn:escapeXml(liabilityContainer.liabilityRef)}" />
    <span class="hint"><fmt:message key="hint.liability-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(liabilityContainer.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(liabilityContainer.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(liabilityContainer.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(liabilityContainer.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(liabilityContainer.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(liabilityContainer.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:if test="${liabilityContainer.effectiveDate gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-container.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(liabilityContainer.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:if test="${liabilityContainer.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-container.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityContainer.containerNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-container.container-no.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityContainer.settlementDate gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-container.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityContainer.currencyCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-container.currency-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityContainer.remarks == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityContainer.remarks}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityContainer.settlementDate == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityContainer.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(liabilityContainer.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:if test="${liabilityContainer.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-container.insured-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityContainer.settlementDate == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityContainer.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityContainer.approvedFlag gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-container.approved-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityContainer.voyageRef == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityContainer.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityContainer.voyageRef == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityContainer.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityContainer.effectiveDate == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityContainer.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityContainer.insuredName gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-container.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityContainer.lienFlag gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-container.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityContainer.effectiveDate gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-container.effective-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityContainer.statusCode == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityContainer.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityContainer.liabilityRef == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityContainer.liabilityRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityContainer.lienFlag gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-container.lien-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(liabilityContainer.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:if test="${liabilityContainer.containerNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-container.container-no.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityContainer.insuredName gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-container.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityContainer.statusCode gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-container.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityContainer.effectiveDate == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityContainer.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityContainer.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-container.voyage-ref.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
