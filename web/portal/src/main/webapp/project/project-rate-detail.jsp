<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- project-rate-detail: project rate for sanction screening --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Project Rate" />
</jsp:include>
<div class="qnm-page qnm-project-rate">
  <h1>Project Rate</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Rate no</th>
      <th>Project ref</th>
      <th>Port of loading</th>
      <th>Gross weight kg</th>
      <th>Voyage ref</th>
      <th>Status code</th>
      <th>Net amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${projectRateList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.rateNo}" /></td>
          <td><c:out value="${row.projectRef}" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${projectRate.createdBy gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-rate.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${projectRate.cancelledFlag gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-rate.cancelled-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(projectRate.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(projectRate.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:if test="${projectRate.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-rate.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${projectRate.projectRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-rate.project-ref.notice" />
    </div>
  </c:if>
  <c:if test="${projectRate.brokerRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-rate.broker-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectRate.perilCode == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectRate.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(projectRate.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:choose>
    <c:when test="${projectRate.portOfLoading == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectRate.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectRate.voyageRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-rate.voyage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectRate.brokerRef == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectRate.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectRate.projectRef == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectRate.projectRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectRate.cancelledFlag gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-rate.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectRate.cancelledFlag == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectRate.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(projectRate.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(projectRate.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(projectRate.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(projectRate.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(projectRate.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(projectRate.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:if test="${projectRate.createdBy gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-rate.created-by.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(projectRate.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:choose>
    <c:when test="${projectRate.perilCode == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectRate.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectRate.createdBy == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectRate.createdBy}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
