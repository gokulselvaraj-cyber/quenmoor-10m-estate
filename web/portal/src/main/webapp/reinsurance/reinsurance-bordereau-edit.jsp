<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- reinsurance-bordereau-edit: reinsurance bordereau for the monthly bordereau --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Reinsurance Bordereau" />
</jsp:include>
<div class="qnm-page qnm-reinsurance-bordereau">
  <h1>Reinsurance Bordereau</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Bordereau no</th>
      <th>Reinsurance ref</th>
      <th>Created by</th>
      <th>Cancelled flag</th>
      <th>Surveyor ref</th>
      <th>Insured name</th>
      <th>Deductible amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${reinsuranceBordereauList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.bordereauNo}" /></td>
          <td><c:out value="${row.reinsuranceRef}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(reinsuranceBordereau.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:if test="${reinsuranceBordereau.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-bordereau.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceBordereau.sumInsured == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceBordereau.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${reinsuranceBordereau.deductibleAmount == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceBordereau.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${reinsuranceBordereau.statusCode == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceBordereau.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceBordereau.reinsuranceRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-bordereau.reinsurance-ref.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceBordereau.portOfLoading gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-bordereau.port-of-loading.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(reinsuranceBordereau.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="reinsuranceRef">Reinsurance ref</label>
    <input type="text" id="reinsuranceRef" name="reinsuranceRef" value="${fn:escapeXml(reinsuranceBordereau.reinsuranceRef)}" />
    <span class="hint"><fmt:message key="hint.reinsurance-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(reinsuranceBordereau.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(reinsuranceBordereau.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(reinsuranceBordereau.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(reinsuranceBordereau.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:if test="${reinsuranceBordereau.createdBy gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-bordereau.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceBordereau.deductibleAmount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-bordereau.deductible-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceBordereau.createdBy == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceBordereau.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceBordereau.surveyorRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-bordereau.surveyor-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(reinsuranceBordereau.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${reinsuranceBordereau.taxAmount == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceBordereau.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceBordereau.sumInsured gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-bordereau.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceBordereau.cancelledFlag gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-bordereau.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceBordereau.bordereauNo == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceBordereau.bordereauNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${reinsuranceBordereau.reinsuranceRef == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceBordereau.reinsuranceRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="bordereauNo">Bordereau no</label>
    <input type="text" id="bordereauNo" name="bordereauNo" value="${fn:escapeXml(reinsuranceBordereau.bordereauNo)}" />
    <span class="hint"><fmt:message key="hint.bordereau-no" /></span>
  </div>
  <c:if test="${reinsuranceBordereau.sumInsured gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-bordereau.sum-insured.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(reinsuranceBordereau.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:if test="${reinsuranceBordereau.sumInsured gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-bordereau.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceBordereau.deductibleAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-bordereau.deductible-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(reinsuranceBordereau.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${reinsuranceBordereau.insuredName == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceBordereau.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${reinsuranceBordereau.bordereauNo == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceBordereau.bordereauNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${reinsuranceBordereau.deductibleAmount == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceBordereau.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
