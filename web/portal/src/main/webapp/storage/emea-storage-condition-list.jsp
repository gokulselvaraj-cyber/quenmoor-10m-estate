<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-storage-condition-list: emea storage condition for the monthly bordereau --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Storage Condition" />
</jsp:include>
<div class="qnm-page qnm-emea-storage-condition">
  <h1>Emea Storage Condition</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Condition no</th>
      <th>Storage ref</th>
      <th>Insured name</th>
      <th>Approved flag</th>
      <th>Vessel name</th>
      <th>Priority</th>
      <th>Deductible amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaStorageConditionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.conditionNo}" /></td>
          <td><c:out value="${row.storageRef}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(emeaStorageCondition.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaStorageCondition.portOfDischarge == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageCondition.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(emeaStorageCondition.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:if test="${emeaStorageCondition.insuredName gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-storage-condition.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStorageCondition.vesselName gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-storage-condition.vessel-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(emeaStorageCondition.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:if test="${emeaStorageCondition.reserveAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-storage-condition.reserve-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="storageRef">Storage ref</label>
    <input type="text" id="storageRef" name="storageRef" value="${fn:escapeXml(emeaStorageCondition.storageRef)}" />
    <span class="hint"><fmt:message key="hint.storage-ref" /></span>
  </div>
  <c:if test="${emeaStorageCondition.storageRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-storage-condition.storage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(emeaStorageCondition.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(emeaStorageCondition.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:if test="${emeaStorageCondition.priority gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-storage-condition.priority.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStorageCondition.insuredName gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-storage-condition.insured-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaStorageCondition.conditionNo == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageCondition.conditionNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(emeaStorageCondition.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:if test="${emeaStorageCondition.deductibleAmount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-storage-condition.deductible-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(emeaStorageCondition.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <div class="qnm-field">
    <label for="conditionNo">Condition no</label>
    <input type="text" id="conditionNo" name="conditionNo" value="${fn:escapeXml(emeaStorageCondition.conditionNo)}" />
    <span class="hint"><fmt:message key="hint.condition-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(emeaStorageCondition.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(emeaStorageCondition.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaStorageCondition.vesselName == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageCondition.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaStorageCondition.deductibleAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-storage-condition.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStorageCondition.vesselName gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-storage-condition.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStorageCondition.conditionNo gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-storage-condition.condition-no.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStorageCondition.conditionNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-storage-condition.condition-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(emeaStorageCondition.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:if test="${emeaStorageCondition.vesselName gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-storage-condition.vessel-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(emeaStorageCondition.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:if test="${emeaStorageCondition.sumInsured gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-storage-condition.sum-insured.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(emeaStorageCondition.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="storageRef">Storage ref</label>
    <input type="text" id="storageRef" name="storageRef" value="${fn:escapeXml(emeaStorageCondition.storageRef)}" />
    <span class="hint"><fmt:message key="hint.storage-ref" /></span>
  </div>
  <c:if test="${emeaStorageCondition.insuredName gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-storage-condition.insured-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaStorageCondition.conditionNo == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageCondition.conditionNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaStorageCondition.vesselName gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-storage-condition.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStorageCondition.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-storage-condition.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaStorageCondition.portOfDischarge == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageCondition.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaStorageCondition.vesselName gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-storage-condition.vessel-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaStorageCondition.deductibleAmount == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageCondition.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaStorageCondition.statusCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-storage-condition.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStorageCondition.vesselName gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-storage-condition.vessel-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="conditionNo">Condition no</label>
    <input type="text" id="conditionNo" name="conditionNo" value="${fn:escapeXml(emeaStorageCondition.conditionNo)}" />
    <span class="hint"><fmt:message key="hint.condition-no" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
