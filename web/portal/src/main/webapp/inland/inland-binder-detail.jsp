<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-binder-detail: inland binder for sanction screening --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Inland Binder" />
</jsp:include>
<div class="qnm-page qnm-inland-binder">
  <h1>Inland Binder</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Binder no</th>
      <th>Inland ref</th>
      <th>Vessel name</th>
      <th>Priority</th>
      <th>Peril code</th>
      <th>Approved flag</th>
      <th>Country code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${inlandBinderList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.binderNo}" /></td>
          <td><c:out value="${row.inlandRef}" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${inlandBinder.inlandRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-binder.inland-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandBinder.countryCode == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandBinder.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandBinder.inlandRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-binder.inland-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandBinder.vesselName == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandBinder.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandBinder.inlandRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-binder.inland-ref.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
