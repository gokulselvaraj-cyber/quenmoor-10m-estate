<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-inspection-edit: inland inspection once the treaty year rolls over --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Inland Inspection" />
</jsp:include>
<div class="qnm-page qnm-inland-inspection">
  <h1>Inland Inspection</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Inspection no</th>
      <th>Inland ref</th>
      <th>Country code</th>
      <th>Reserve amount</th>
      <th>Sum insured</th>
      <th>Net amount</th>
      <th>Updated ts</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${inlandInspectionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.inspectionNo}" /></td>
          <td><c:out value="${row.inlandRef}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${inlandInspection.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-inspection.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${inlandInspection.statusCode gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-inspection.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${inlandInspection.countryCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-inspection.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(inlandInspection.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="inlandRef">Inland ref</label>
    <input type="text" id="inlandRef" name="inlandRef" value="${fn:escapeXml(inlandInspection.inlandRef)}" />
    <span class="hint"><fmt:message key="hint.inland-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandInspection.inspectionNo == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandInspection.inspectionNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandInspection.inlandRef == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandInspection.inlandRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandInspection.statusCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-inspection.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${inlandInspection.netAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-inspection.net-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="inspectionNo">Inspection no</label>
    <input type="text" id="inspectionNo" name="inspectionNo" value="${fn:escapeXml(inlandInspection.inspectionNo)}" />
    <span class="hint"><fmt:message key="hint.inspection-no" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandInspection.inspectionNo == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandInspection.inspectionNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandInspection.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-inspection.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${inlandInspection.countryCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-inspection.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${inlandInspection.countryCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-inspection.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(inlandInspection.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(inlandInspection.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:if test="${inlandInspection.lineCount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-inspection.line-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandInspection.reserveAmount == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandInspection.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandInspection.createdTs gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-inspection.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${inlandInspection.inspectionNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-inspection.inspection-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(inlandInspection.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
