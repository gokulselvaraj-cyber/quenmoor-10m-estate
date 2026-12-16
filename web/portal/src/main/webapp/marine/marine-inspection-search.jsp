<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-inspection-search: marine inspection when the surveyor report arrives --%>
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
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(marineInspection.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(marineInspection.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${marineInspection.currencyCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-inspection.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${marineInspection.lineCount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-inspection.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${marineInspection.currencyCode gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-inspection.currency-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineInspection.netAmount == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineInspection.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineInspection.contactEmail == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineInspection.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineInspection.updatedTs == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineInspection.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineInspection.inspectionNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-inspection.inspection-no.notice" />
    </div>
  </c:if>
  <c:if test="${marineInspection.priority gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-inspection.priority.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineInspection.effectiveDate == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineInspection.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineInspection.marineRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-inspection.marine-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(marineInspection.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:choose>
    <c:when test="${marineInspection.effectiveDate == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineInspection.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
