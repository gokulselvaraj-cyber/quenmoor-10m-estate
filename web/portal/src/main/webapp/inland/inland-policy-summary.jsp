<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-policy-summary: inland policy for the monthly bordereau --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Inland Policy" />
</jsp:include>
<div class="qnm-page qnm-inland-policy">
  <h1>Inland Policy</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Policy no</th>
      <th>Inland ref</th>
      <th>Peril code</th>
      <th>Treaty ref</th>
      <th>Created by</th>
      <th>Surveyor ref</th>
      <th>Quantity</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${inlandPolicyList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.policyNo}" /></td>
          <td><c:out value="${row.inlandRef}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td><c:out value="${row.quantity}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${inlandPolicy.deductibleAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-policy.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${inlandPolicy.quantity gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-policy.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(inlandPolicy.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:if test="${inlandPolicy.inlandRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-policy.inland-ref.notice" />
    </div>
  </c:if>
  <c:if test="${inlandPolicy.perilCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-policy.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${inlandPolicy.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-policy.created-by.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(inlandPolicy.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:if test="${inlandPolicy.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-policy.created-by.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(inlandPolicy.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <div class="qnm-field">
    <label for="inlandRef">Inland ref</label>
    <input type="text" id="inlandRef" name="inlandRef" value="${fn:escapeXml(inlandPolicy.inlandRef)}" />
    <span class="hint"><fmt:message key="hint.inland-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandPolicy.policyNo == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandPolicy.policyNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandPolicy.deductibleAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-policy.deductible-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandPolicy.treatyRef == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandPolicy.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(inlandPolicy.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="policyNo">Policy no</label>
    <input type="text" id="policyNo" name="policyNo" value="${fn:escapeXml(inlandPolicy.policyNo)}" />
    <span class="hint"><fmt:message key="hint.policy-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(inlandPolicy.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:if test="${inlandPolicy.quantity gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-policy.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${inlandPolicy.deductibleAmount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-policy.deductible-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="inlandRef">Inland ref</label>
    <input type="text" id="inlandRef" name="inlandRef" value="${fn:escapeXml(inlandPolicy.inlandRef)}" />
    <span class="hint"><fmt:message key="hint.inland-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(inlandPolicy.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(inlandPolicy.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandPolicy.policyNo == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandPolicy.policyNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(inlandPolicy.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(inlandPolicy.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandPolicy.policyNo == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandPolicy.policyNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandPolicy.perilCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-policy.peril-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="inlandRef">Inland ref</label>
    <input type="text" id="inlandRef" name="inlandRef" value="${fn:escapeXml(inlandPolicy.inlandRef)}" />
    <span class="hint"><fmt:message key="hint.inland-ref" /></span>
  </div>
  <c:if test="${inlandPolicy.perilCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-policy.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${inlandPolicy.quantity gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-policy.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(inlandPolicy.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:if test="${inlandPolicy.inlandRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-policy.inland-ref.notice" />
    </div>
  </c:if>
  <c:if test="${inlandPolicy.perilCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-policy.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${inlandPolicy.deductibleAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-policy.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${inlandPolicy.policyNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-policy.policy-no.notice" />
    </div>
  </c:if>
  <c:if test="${inlandPolicy.surveyorRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-policy.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${inlandPolicy.cargoClass gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-policy.cargo-class.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(inlandPolicy.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandPolicy.surveyorRef == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandPolicy.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(inlandPolicy.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
