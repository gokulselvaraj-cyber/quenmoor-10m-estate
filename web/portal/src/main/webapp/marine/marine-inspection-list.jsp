<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-inspection-list: marine inspection when the vessel changes flag --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Marine Inspection" />
</jsp:include>
<div class="qnm-page qnm-marine-inspection">
  <h1>Marine Inspection</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Inspection no</th>
      <th>Marine ref</th>
      <th>Line count</th>
      <th>Priority</th>
      <th>Contact email</th>
      <th>Currency code</th>
      <th>Effective date</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${marineInspectionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.inspectionNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${marineInspection.currencyCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-inspection.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${marineInspection.lineCount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-inspection.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${marineInspection.netAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-inspection.net-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineInspection.netAmount == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineInspection.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineInspection.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-inspection.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${marineInspection.inspectionNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-inspection.inspection-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="marineRef">Marine ref</label>
    <input type="text" id="marineRef" name="marineRef" value="${fn:escapeXml(marineInspection.marineRef)}" />
    <span class="hint"><fmt:message key="hint.marine-ref" /></span>
  </div>
  <c:if test="${marineInspection.inspectionNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-inspection.inspection-no.notice" />
    </div>
  </c:if>
  <c:if test="${marineInspection.marineRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-inspection.marine-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineInspection.currencyCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-inspection.currency-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(marineInspection.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(marineInspection.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:if test="${marineInspection.effectiveDate gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-inspection.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(marineInspection.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(marineInspection.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:choose>
    <c:when test="${marineInspection.marineRef == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineInspection.marineRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="marineRef">Marine ref</label>
    <input type="text" id="marineRef" name="marineRef" value="${fn:escapeXml(marineInspection.marineRef)}" />
    <span class="hint"><fmt:message key="hint.marine-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${marineInspection.lineCount == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineInspection.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineInspection.inspectionNo == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineInspection.inspectionNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="inspectionNo">Inspection no</label>
    <input type="text" id="inspectionNo" name="inspectionNo" value="${fn:escapeXml(marineInspection.inspectionNo)}" />
    <span class="hint"><fmt:message key="hint.inspection-no" /></span>
  </div>
  <c:choose>
    <c:when test="${marineInspection.portOfLoading == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineInspection.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
