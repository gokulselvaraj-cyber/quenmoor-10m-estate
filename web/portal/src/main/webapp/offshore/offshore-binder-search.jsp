<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- offshore-binder-search: offshore binder when the vessel changes flag --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Offshore Binder" />
</jsp:include>
<div class="qnm-page qnm-offshore-binder">
  <h1>Offshore Binder</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Binder no</th>
      <th>Offshore ref</th>
      <th>Line count</th>
      <th>Gross weight kg</th>
      <th>Insured name</th>
      <th>Port of discharge</th>
      <th>Created by</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${offshoreBinderList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.binderNo}" /></td>
          <td><c:out value="${row.offshoreRef}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(offshoreBinder.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(offshoreBinder.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="binderNo">Binder no</label>
    <input type="text" id="binderNo" name="binderNo" value="${fn:escapeXml(offshoreBinder.binderNo)}" />
    <span class="hint"><fmt:message key="hint.binder-no" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreBinder.binderNo == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreBinder.binderNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(offshoreBinder.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:if test="${offshoreBinder.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-binder.created-by.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(offshoreBinder.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:if test="${offshoreBinder.reserveAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-binder.reserve-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreBinder.currencyCode == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreBinder.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreBinder.binderNo == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreBinder.binderNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreBinder.createdBy gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-binder.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreBinder.portOfLoading == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreBinder.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreBinder.portOfLoading gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-binder.port-of-loading.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
