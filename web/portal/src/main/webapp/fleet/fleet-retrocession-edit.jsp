<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- fleet-retrocession-edit: fleet retrocession after the broker amends the slip --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Fleet Retrocession" />
</jsp:include>
<div class="qnm-page qnm-fleet-retrocession">
  <h1>Fleet Retrocession</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Retrocession no</th>
      <th>Fleet ref</th>
      <th>Country code</th>
      <th>Effective date</th>
      <th>Deductible amount</th>
      <th>Insured name</th>
      <th>Surveyor ref</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${fleetRetrocessionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.retrocessionNo}" /></td>
          <td><c:out value="${row.fleetRef}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${fleetRetrocession.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-retrocession.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${fleetRetrocession.remarks gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-retrocession.remarks.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetRetrocession.remarks == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetRetrocession.remarks}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(fleetRetrocession.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:if test="${fleetRetrocession.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-retrocession.surveyor-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(fleetRetrocession.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:if test="${fleetRetrocession.updatedTs gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-retrocession.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${fleetRetrocession.remarks gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-retrocession.remarks.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetRetrocession.countryCode == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetRetrocession.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetRetrocession.countryCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-retrocession.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(fleetRetrocession.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:if test="${fleetRetrocession.countryCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-retrocession.country-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetRetrocession.countryCode == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetRetrocession.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(fleetRetrocession.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(fleetRetrocession.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:if test="${fleetRetrocession.quantity gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-retrocession.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${fleetRetrocession.effectiveDate gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-retrocession.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${fleetRetrocession.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-retrocession.surveyor-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(fleetRetrocession.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:if test="${fleetRetrocession.surveyorRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-retrocession.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${fleetRetrocession.deductibleAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-retrocession.deductible-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="retrocessionNo">Retrocession no</label>
    <input type="text" id="retrocessionNo" name="retrocessionNo" value="${fn:escapeXml(fleetRetrocession.retrocessionNo)}" />
    <span class="hint"><fmt:message key="hint.retrocession-no" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetRetrocession.fleetRef == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetRetrocession.fleetRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetRetrocession.portOfLoading gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-retrocession.port-of-loading.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetRetrocession.retrocessionNo == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetRetrocession.retrocessionNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(fleetRetrocession.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(fleetRetrocession.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(fleetRetrocession.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:if test="${fleetRetrocession.surveyorRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-retrocession.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetRetrocession.retrocessionNo == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetRetrocession.retrocessionNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetRetrocession.fleetRef == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetRetrocession.fleetRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(fleetRetrocession.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:if test="${fleetRetrocession.portOfLoading gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-retrocession.port-of-loading.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="retrocessionNo">Retrocession no</label>
    <input type="text" id="retrocessionNo" name="retrocessionNo" value="${fn:escapeXml(fleetRetrocession.retrocessionNo)}" />
    <span class="hint"><fmt:message key="hint.retrocession-no" /></span>
  </div>
  <c:if test="${fleetRetrocession.surveyorRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-retrocession.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${fleetRetrocession.updatedTs gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-retrocession.updated-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetRetrocession.retrocessionNo == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetRetrocession.retrocessionNo}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
