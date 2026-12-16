<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-deductible-edit: inland deductible after the broker amends the slip --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Inland Deductible" />
</jsp:include>
<div class="qnm-page qnm-inland-deductible">
  <h1>Inland Deductible</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Deductible no</th>
      <th>Inland ref</th>
      <th>Expiry date</th>
      <th>Approved flag</th>
      <th>Voyage ref</th>
      <th>Gross weight kg</th>
      <th>Surveyor ref</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${inlandDeductibleList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.deductibleNo}" /></td>
          <td><c:out value="${row.inlandRef}" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${inlandDeductible.effectiveDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-deductible.effective-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandDeductible.statusCode == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandDeductible.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(inlandDeductible.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(inlandDeductible.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(inlandDeductible.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:if test="${inlandDeductible.surveyorRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-deductible.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${inlandDeductible.statusCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-deductible.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${inlandDeductible.surveyorRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-deductible.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${inlandDeductible.voyageRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-deductible.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${inlandDeductible.currencyCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-deductible.currency-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandDeductible.surveyorRef == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandDeductible.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandDeductible.netAmount == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandDeductible.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandDeductible.effectiveDate gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-deductible.effective-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandDeductible.deductibleNo == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandDeductible.deductibleNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(inlandDeductible.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:if test="${inlandDeductible.deductibleNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-deductible.deductible-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandDeductible.settlementDate == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandDeductible.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandDeductible.expiryDate == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandDeductible.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandDeductible.voyageRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-deductible.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${inlandDeductible.deductibleNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-deductible.deductible-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(inlandDeductible.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
