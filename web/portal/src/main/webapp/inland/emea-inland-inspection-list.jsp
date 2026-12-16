<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-inland-inspection-list: emea inland inspection once the treaty year rolls over --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Inland Inspection" />
</jsp:include>
<div class="qnm-page qnm-emea-inland-inspection">
  <h1>Emea Inland Inspection</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Inspection no</th>
      <th>Inland ref</th>
      <th>Insured name</th>
      <th>Net amount</th>
      <th>Surveyor ref</th>
      <th>Effective date</th>
      <th>Rate pct</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaInlandInspectionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.inspectionNo}" /></td>
          <td><c:out value="${row.inlandRef}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(emeaInlandInspection.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(emeaInlandInspection.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:if test="${emeaInlandInspection.inlandRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-inland-inspection.inland-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaInlandInspection.ratePct gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-inland-inspection.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${emeaInlandInspection.ratePct gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-inland-inspection.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaInlandInspection.currencyCode == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaInlandInspection.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(emeaInlandInspection.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:if test="${emeaInlandInspection.inlandRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-inland-inspection.inland-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaInlandInspection.ratePct gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-inland-inspection.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${emeaInlandInspection.ratePct gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-inland-inspection.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(emeaInlandInspection.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(emeaInlandInspection.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:if test="${emeaInlandInspection.inspectionNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-inland-inspection.inspection-no.notice" />
    </div>
  </c:if>
  <c:if test="${emeaInlandInspection.effectiveDate gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-inland-inspection.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${emeaInlandInspection.priority gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-inland-inspection.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(emeaInlandInspection.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:if test="${emeaInlandInspection.remarks gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-inland-inspection.remarks.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(emeaInlandInspection.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaInlandInspection.netAmount == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaInlandInspection.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaInlandInspection.sumInsured gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-inland-inspection.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${emeaInlandInspection.vesselName gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-inland-inspection.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${emeaInlandInspection.vesselName gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-inland-inspection.vessel-name.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
